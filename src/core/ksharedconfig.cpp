/*
    This file is part of the KDE libraries
    SPDX-FileCopyrightText: 1999 Preston Brown <pbrown@kde.org>
    SPDX-FileCopyrightText: 1997-1999 Matthias Kalle Dalheimer <kalle@kde.org>
    SPDX-FileCopyrightText: 2024 Harald Sitter <sitter@kde.org>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "ksharedconfig.h"
#include "kconfig_core_log_settings.h"
#include "kconfig_p.h"
#include "kconfiggroup.h"
#include <QCoreApplication>
#include <QHash>
#include <QMutex>
#include <QThread>
#include <QThreadStorage>

using namespace Qt::StringLiterals;

void _k_globalMainConfigSyncAndCleanup();

using SharedConfigList = QList<KSharedConfig *>;

class GlobalSharedConfig;

// The thread list each config was added to. The last reference to a config can be dropped
// on another thread, so ~KSharedConfig cannot use the current thread's list.
struct SharedConfigRegistry {
    QMutex mutex;
    QHash<const KSharedConfig *, GlobalSharedConfig *> owners;
};
Q_GLOBAL_STATIC(SharedConfigRegistry, s_registry)

class GlobalSharedConfig
{
public:
    GlobalSharedConfig()
        : wasTestModeEnabled(false)
    {
        if (!qApp || QThread::currentThread() == qApp->thread()) {
            // At application shutdown, sync the main config while the QCoreApplication is
            // still alive and then free this thread's shared config.
            qAddPostRoutine(&_k_globalMainConfigSyncAndCleanup);
        }
        // In other threads, QThreadStorage takes care of deleting the GlobalSharedConfigList when
        // the thread exits.
    }

    ~GlobalSharedConfig()
    {
        // Configs of this thread can still be referenced from other threads
        if (SharedConfigRegistry *registry = s_registry()) {
            QMutexLocker locker(&registry->mutex);
            detachConfigs(registry);
        }
    }

    // Requires the registry mutex
    void detachConfigs(SharedConfigRegistry *registry)
    {
        for (const KSharedConfig *config : std::as_const(configList)) {
            registry->owners.remove(config);
        }
        configList.clear();
    }

    SharedConfigList configList;
    // in addition to the list, we need to hold the main config,
    // so that it's not created and destroyed all the time.
    KSharedConfigPtr mainConfig;
    bool wasTestModeEnabled;
};

static QThreadStorage<GlobalSharedConfig *> s_storage;
template<typename T>
T *perThreadGlobalStatic()
{
    if (!s_storage.hasLocalData()) {
        s_storage.setLocalData(new T);
    }
    return s_storage.localData();
}

// Q_GLOBAL_STATIC(GlobalSharedConfigList, globalSharedConfigList), but per thread:
static GlobalSharedConfig *globalSharedConfig()
{
    return perThreadGlobalStatic<GlobalSharedConfig>();
}

// Fails when another thread is dropping the last reference, its ~KSharedConfig then waits for the registry mutex
static bool tryRef(KSharedConfig *config)
{
    int count = config->ref.loadRelaxed();
    while (count > 0) {
        if (config->ref.testAndSetOrdered(count, count + 1, count)) {
            return true;
        }
    }
    return false;
}

namespace
{
[[nodiscard]] QString migrateStateRc(const QString &fileName)
{
    // Migrate from an old legacy path to new spec compliant ~/.local/state/
    // https://gitlab.freedesktop.org/xdg/xdg-specs/-/blob/master/basedir/basedir-spec.xml
    // TODO KF7: refactor openStateConfig so it always opens from XDG_STATE_HOME instead of the legacy when on an XDG platform

    if (QFileInfo(fileName).isAbsolute()) {
        return fileName;
    }

    const QString xdgStateHome = QStandardPaths::writableLocation(QStandardPaths::GenericStateLocation);
    if (fileName.startsWith(xdgStateHome)) [[unlikely]] {
        return fileName;
    }

    QString newPath = xdgStateHome + '/'_L1 + fileName; // intentionally not const so it can be move returned
    QString oldPath = QStandardPaths::locate(QStandardPaths::AppDataLocation, fileName);
    if (oldPath.isEmpty()) { // nothing to migrate
        return newPath;
    }
    if (QFile::exists(oldPath) && QFile::exists(newPath)) {
        qCDebug(KCONFIG_CORE_LOG) << "Old staterc and new staterc found. Not migrating! Using new path" << newPath;
        return newPath;
    }

    if (QFile::exists(newPath)) { // already migrated
        return newPath;
    }

    // Migrate legacy files.
    // On failure we return the new path because we want higher level technology to surface the new path for read/write errors.
    if (!QDir().exists(xdgStateHome)) {
        if (!QDir().mkpath(xdgStateHome)) {
            qCWarning(KCONFIG_CORE_LOG) << "Failed to make state directory" << xdgStateHome;
            return newPath;
        }
    }
    qCInfo(KCONFIG_CORE_LOG) << "Migrating old staterc" << oldPath << "->" << newPath;
    if (!QFile::rename(oldPath, newPath)) {
        qCWarning(KCONFIG_CORE_LOG) << "Failed to migrate" << oldPath << "->" << newPath;
        return newPath;
    }

    return newPath;
}
} // namespace

void _k_globalMainConfigSyncAndCleanup()
{
    // Sync the main config while the QCoreApplication is still alive, so QLockFile can
    // still resolve the application name.
    if (KSharedConfigPtr mainConfig = globalSharedConfig()->mainConfig) {
        mainConfig->syncNow();
    }

    // __SANITIZE_ADDRESS__ is defined by GCC, Clang 14 and later, and MSVC when building
    // with AddressSanitizer, which includes LeakSanitizer.
#ifdef __SANITIZE_ADDRESS__
    // Free this thread's GlobalSharedConfig now, while a post routine still runs and the
    // main thread is still alive. QThreadStorage would otherwise free it at thread
    // teardown, which happens after LeakSanitizer has reported, so the instance shows up
    // as leaked. Passing nullptr deletes the held instance and clears the slot, so
    // hasLocalData() reads false and a later openConfig() creates a fresh one. This is
    // only built under the sanitizer, the normal teardown is fine otherwise.
    s_storage.setLocalData(nullptr);
#endif
}

KSharedConfigPtr KSharedConfig::openConfig(const QString &_fileName, OpenFlags flags, QStandardPaths::StandardLocation resType)
{
    QString fileName(_fileName);
    GlobalSharedConfig *global = globalSharedConfig();
    if (fileName.isEmpty() && !flags.testFlag(KConfig::SimpleConfig)) {
        // Determine the config file name that KConfig will make up (see KConfigPrivate::changeFileName)
        fileName = KConfig::mainConfigName();
    }

    if (!global->wasTestModeEnabled && QStandardPaths::isTestModeEnabled()) {
        global->wasTestModeEnabled = true;
        {
            QMutexLocker locker(&s_registry()->mutex);
            global->detachConfigs(s_registry());
        }
        global->mainConfig = nullptr;
    }

    {
        QMutexLocker locker(&s_registry()->mutex);
        for (auto *cfg : std::as_const(global->configList)) {
            if (cfg->name() == fileName && cfg->d_ptr->openFlags == flags && cfg->locationType() == resType && tryRef(cfg)) {
                return KSharedConfigPtr(cfg, QAdoptSharedDataTag{});
            }
        }
    }

    KSharedConfigPtr ptr(new KSharedConfig(fileName, flags, resType));

    if (_fileName.isEmpty() && flags == FullConfig && resType == QStandardPaths::GenericConfigLocation) {
        global->mainConfig = ptr;

        const bool isMainThread = !qApp || QThread::currentThread() == qApp->thread();
        static bool userWarned = false;
        if (isMainThread && !userWarned) {
            userWarned = true;
            const bool isReadOnly = qEnvironmentVariableIsEmpty("KDE_HOME_READONLY");
            if (isReadOnly && QCoreApplication::applicationName() != QLatin1String("kdialog")) {
                if (ptr->group(QStringLiteral("General")).readEntry(QStringLiteral("warn_unwritable_config"), true)) {
                    ptr->isConfigWritable(true);
                }
            }
        }
    }

    return ptr;
}

KSharedConfig::Ptr KSharedConfig::openStateConfig(const QString &_fileName)
{
    QString fileName(_fileName);

    if (fileName.isEmpty()) {
        fileName = QCoreApplication::applicationName() + QLatin1String("staterc");
    }

    return openConfig(migrateStateRc(fileName), SimpleConfig, QStandardPaths::GenericStateLocation);
}

KSharedConfig::KSharedConfig(const QString &fileName, OpenFlags flags, QStandardPaths::StandardLocation resType)
    : KConfig(fileName, flags, resType)
{
    GlobalSharedConfig *global = globalSharedConfig();
    QMutexLocker locker(&s_registry()->mutex);
    global->configList.append(this);
    s_registry()->owners.insert(this, global);
}

KSharedConfig::~KSharedConfig()
{
    if (SharedConfigRegistry *registry = s_registry()) {
        QMutexLocker locker(&registry->mutex);
        if (GlobalSharedConfig *owner = registry->owners.take(this)) {
            owner->configList.removeAll(this);
        }
    }
}

KConfigGroup KSharedConfig::groupImpl(const QString &groupName)
{
    KSharedConfigPtr ptr(this);
    return KConfigGroup(ptr, groupName);
}

const KConfigGroup KSharedConfig::groupImpl(const QString &groupName) const
{
    const KSharedConfigPtr ptr(const_cast<KSharedConfig *>(this));
    return KConfigGroup(ptr, groupName);
}

/*
   This file is part of the KDE libraries
   SPDX-FileCopyrightText: 2012 David Faure <faure@kde.org>
   SPDX-FileCopyrightText: 2024 Harald Sitter <sitter@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include <QTest>
#include <QThread>
#include <kconfiggroup.h>
#include <ksharedconfig.h>

using namespace Qt::StringLiterals;

class KSharedConfigTest : public QObject
{
    Q_OBJECT
private Q_SLOTS:
    void initTestCase();
    void testUnicity();
    void testAnonymousConfig();
    void testReadWrite();
    void testReadWriteSync();
    void testQrcFile();
    void testReleaseOnOtherThread();
    void testOpenWhileOtherThreadReleases();

#if !defined(Q_OS_WINDOWS) && !defined(Q_OS_ANDROID) && !defined(Q_OS_OSX) // m_stateDirPath is only applicable on XDG systems
    void testState()
    {
        auto config = KSharedConfig::openStateConfig();
        config->group(u"Test"_s).writeEntry("Test", true);
        config->syncNow();
        QVERIFY(QFile::exists(m_stateDirPath + "/"_L1 + QCoreApplication::applicationName() + "staterc"_L1));
    }

    void testStateName()
    {
        auto config = KSharedConfig::openStateConfig(u"foobar"_s);
        config->group(u"Test"_s).writeEntry("Test", true);
        config->syncNow();
        QVERIFY(QFile::exists(m_stateDirPath + "/foobar"_L1));
    }

    void testStateAbsolute()
    {
        QDir().mkpath(m_stateDirPath);
        const QString path = m_stateDirPath + "/randomsubdir/hellostate"_L1;
        auto config = KSharedConfig::openStateConfig(path);
        config->group(u"Test"_s).writeEntry("Test", true);
        config->syncNow();
        QVERIFY(QFile::exists(path));
    }

    void testStateMigration()
    {
        QDir().mkpath(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
        // Migrate from old file to new file if new file doesn't exist yet
        const QString oldPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/"_L1 + QCoreApplication::applicationName() + "staterc"_L1;
        QVERIFY(QFile(oldPath).open(QFile::WriteOnly | QFile::Truncate));
        QVERIFY(QFile::exists(oldPath));
        const QString newPath = m_stateDirPath + "/"_L1 + QCoreApplication::applicationName() + "staterc"_L1;
        if (QFile::exists(newPath)) {
            QFile::remove(newPath); // make sure new file doesn't exist so we can write to it
        }

        auto config = KSharedConfig::openStateConfig();
        config->group(u"Test"_s).writeEntry("Test", true);
        config->syncNow();
        QVERIFY(!QFile::exists(oldPath));
        QVERIFY(QFile::exists(newPath));
    }

    void testStateMigrationClash()
    {
        QDir().mkpath(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
        // Both old and new staterc exist -> keep both
        const QString oldPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/"_L1 + QCoreApplication::applicationName() + "staterc"_L1;
        QVERIFY(QFile(oldPath).open(QFile::WriteOnly | QFile::Truncate));
        QVERIFY(QFile::exists(oldPath));
        QDir().mkpath(m_stateDirPath);
        const QString newPath = m_stateDirPath + "/"_L1 + QCoreApplication::applicationName() + "staterc"_L1;
        QVERIFY(QFile(oldPath).open(QFile::WriteOnly | QFile::Truncate));
        QVERIFY(QFile::exists(oldPath));

        auto config = KSharedConfig::openStateConfig();
        config->group(u"Test"_s).writeEntry("Test", true);
        config->syncNow();
        QVERIFY(QFile::exists(oldPath));
        QVERIFY(QFile::exists(newPath));
    }
#endif

private:
    QString m_path;
    QString m_stateDirPath;
};

void KSharedConfigTest::initTestCase()
{
    constexpr auto xdgStateHomeVar = "XDG_STATE_HOME";
    const QString xdgStateHome = QDir::homePath() + u"/.qttest/state"_s;
    qputenv(xdgStateHomeVar, xdgStateHome.toUtf8());
    QStandardPaths::setTestModeEnabled(true);

    m_path =
        QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) + QLatin1Char('/') + QCoreApplication::applicationName() + QStringLiteral("rc");
    QFile::remove(m_path);

    m_stateDirPath = xdgStateHome;
    QFile::remove(m_stateDirPath);
}

void KSharedConfigTest::testUnicity()
{
    KSharedConfig::Ptr cfg1 = KSharedConfig::openConfig();
    KSharedConfig::Ptr cfg2 = KSharedConfig::openConfig();
    QCOMPARE(cfg1.data(), cfg2.data());
}

void KSharedConfigTest::testAnonymousConfig()
{
    QTest::failOnWarning();

    auto config = KSharedConfig::openConfig(QString(), KConfig::SimpleConfig);
    config->group(u"test"_s).writeEntry(u"test"_s, 1);
    QCOMPARE(config->group(u"test"_s).readEntry(u"test"_s, 0), 1);
    QVERIFY(!config->syncNow());
    QCOMPARE(config->group(u"test"_s).readEntry(u"test"_s, 0), 1);

    // The same config is retained for the anonymous config
    auto config2 = KSharedConfig::openConfig(QString(), KConfig::SimpleConfig);
    QCOMPARE(config2->group(u"test"_s).readEntry(u"test"_s, 0), 1);
    QVERIFY(!config2->syncNow());
}

void KSharedConfigTest::testReadWrite()
{
    const int value = 1;
    {
        KConfigGroup cg(KSharedConfig::openConfig(), QStringLiteral("KSharedConfigTest"));
        cg.writeEntry("NumKey", value);
    }
    {
        KConfigGroup cg(KSharedConfig::openConfig(), QStringLiteral("KSharedConfigTest"));
        QCOMPARE(cg.readEntry("NumKey", 0), 1);
    }
}

void KSharedConfigTest::testReadWriteSync()
{
    const int value = 1;
    {
        KConfigGroup cg(KSharedConfig::openConfig(), QStringLiteral("KSharedConfigTest"));
        cg.writeEntry("NumKey", value);
    }
    QVERIFY(!QFile::exists(m_path));
    QVERIFY(KSharedConfig::openConfig()->syncNow());
    QVERIFY(QFile::exists(m_path));
    {
        KConfigGroup cg(KSharedConfig::openConfig(), QStringLiteral("KSharedConfigTest"));
        QCOMPARE(cg.readEntry("NumKey", 0), 1);
    }
}

void KSharedConfigTest::testQrcFile()
{
    QVERIFY(QFile::exists(QStringLiteral(":/testdata/test.ini")));
    KSharedConfig::Ptr sharedConfig = KSharedConfig::openConfig(QStringLiteral(":/testdata/test.ini"), KConfig::NoGlobals);
    QVERIFY(sharedConfig);

    KConfigGroup cfg(sharedConfig, QStringLiteral("MainSection"));
    QCOMPARE(cfg.readEntry(QStringLiteral("TestEntry"), QStringLiteral("UnexpectedData")), QStringLiteral("ExpectedData"));
}

void KSharedConfigTest::testReleaseOnOtherThread()
{
    const QString path = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) + "/releaseonotherthreadrc"_L1;
    KSharedConfig::Ptr config = KSharedConfig::openConfig(path, KConfig::SimpleConfig);
    config->group(u"Test"_s).writeEntry("Key", 1);
    config->sync();

    // The last reference is dropped on another thread
    std::unique_ptr<QThread> thread(QThread::create([config = std::move(config)]() mutable {
        config.reset();
    }));
    thread->start();
    QVERIFY(thread->wait());

    config = KSharedConfig::openConfig(path, KConfig::SimpleConfig);
    QCOMPARE(config->group(u"Test"_s).readEntry("Key", 0), 1);
}

void KSharedConfigTest::testOpenWhileOtherThreadReleases()
{
    const QString path = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) + "/openwhileotherthreadreleasesrc"_L1;
    for (int i = 0; i < 200; ++i) {
        KSharedConfig::Ptr config = KSharedConfig::openConfig(path, KConfig::SimpleConfig);
        std::unique_ptr<QThread> thread(QThread::create([config = std::move(config)]() mutable {
            config.reset();
        }));
        thread->start();
        while (!thread->isFinished()) {
            KSharedConfig::Ptr other = KSharedConfig::openConfig(path, KConfig::SimpleConfig);
            QCOMPARE(other->name(), path);
        }
        QVERIFY(thread->wait());
    }
}

QTEST_MAIN(KSharedConfigTest)

#include "ksharedconfigtest.moc"

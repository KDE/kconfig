/*
 * SPDX-FileCopyrightText: 2026 Kai Uwe Broulik <kde@broulik.de>
 *
 * SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#include "krecentfilesmodelqml.h"
#include "krecentfilesmodel_p.h"

#include <KConfigGroup>
#include <KSharedConfig>

#include <QIcon>

static KConfigGroup recentFilesGroup()
{
    return KConfigGroup(KSharedConfig::openStateConfig(), QStringLiteral("RecentFiles"));
}

KRecentFilesModelQml::KRecentFilesModelQml(QObject *parent)
    : KRecentFilesModel(parent)
{
    connect(this, &QAbstractItemModel::rowsInserted, this, [this] {
        Q_EMIT urlsChanged();
    });
    connect(this, &QAbstractItemModel::rowsRemoved, this, [this] {
        Q_EMIT urlsChanged();
    });
    connect(this, &QAbstractItemModel::modelReset, this, [this] {
        Q_EMIT urlsChanged();
    });
}

KRecentFilesModelQml::~KRecentFilesModelQml()
{
    if (m_componentCompleted) {
        save();
    }
}

void KRecentFilesModelQml::classBegin()
{
}

void KRecentFilesModelQml::componentComplete()
{
    load();
    m_componentCompleted = true;
}

void KRecentFilesModelQml::resetMaxItems()
{
    setMaxItems(KRecentFilesModelPrivate::g_maxItemsDefault);
}

QVariant KRecentFilesModelQml::data(const QModelIndex &index, int role) const
{
    QVariant result = KRecentFilesModel::data(index, role);
    if (role == Qt::DecorationRole) {
        // QML doesn't like QIcon...
        return result.value<QIcon>().name();
    }
    return result;
}

void KRecentFilesModelQml::load()
{
    loadEntries(recentFilesGroup());
}

void KRecentFilesModelQml::save()
{
    KConfigGroup group = recentFilesGroup();
    saveEntries(group);
    group.syncNow();
}

#include "moc_krecentfilesmodelqml.cpp"

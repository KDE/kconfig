/*
 * SPDX-FileCopyrightText: 2026 Kai Uwe Broulik <kde@broulik.de>
 *
 * SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#ifndef KRECENTFILESMODELQML_H
#define KRECENTFILESMODELQML_H

#include <QQmlEngine>
#include <QQmlParserStatus>

#include <KRecentFilesModel>

/*!
 * \qmltype RecentFilesModel
 * \inqmlmodule org.kde.config
 * \nativetype KRecentFilesModel
 *
 * \brief A list model of recently opened files.
 *
 * The model is automatically populated from the application's state configuration
 * when it is created.
 *
 * \since 6.34
 */
class KRecentFilesModelQml : public KRecentFilesModel, public QQmlParserStatus
{
    Q_OBJECT
    // This cannot be QML_EXTENDED because that is lazy-loaded but we want to load() automatically when created.
    QML_NAMED_ELEMENT(RecentFilesModel)
    Q_INTERFACES(QQmlParserStatus)

    /*!
     * \qmlproperty int RecentFilesModel::maxItems The maximum number of items in the recent files list.
     */
    Q_PROPERTY(int maxItems READ maxItems WRITE setMaxItems RESET resetMaxItems NOTIFY maxItemsChanged)

    /*!
     * \qmlproperty int RecentFilesModel::urls The list of URLs in the model.
     */
    Q_PROPERTY(QList<QUrl> urls READ urls NOTIFY urlsChanged)

public:
    explicit KRecentFilesModelQml(QObject *parent = nullptr);
    ~KRecentFilesModelQml() override;

    void classBegin() override;
    void componentComplete() override;

    void resetMaxItems();

    Q_SIGNAL void urlsChanged();

    /*!
     * \qmlmethod void RecentFilesModel::load()
     *
     * Reloads the recent files from the application's state configuration.
     */
    Q_INVOKABLE void load();

    /*!
     * \qmlmethod void RecentFilesModel::save()
     *
     * Saves the recent files to the application's state configuration.
     */
    Q_INVOKABLE void save();

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

private:
    bool m_componentCompleted = false;
};

#endif // KRECENTFILESMODELQML_H

/*
    This file is part of the KDE libraries
    SPDX-FileCopyrightText: 1999 Reginald Stadlbauer <reggie@kde.org>
    SPDX-FileCopyrightText: 1999 Simon Hausmann <hausmann@kde.org>
    SPDX-FileCopyrightText: 2000 Nicolas Hadacek <haadcek@kde.org>
    SPDX-FileCopyrightText: 2000 Kurt Granroth <granroth@kde.org>
    SPDX-FileCopyrightText: 2000 Michael Koch <koch@kde.org>
    SPDX-FileCopyrightText: 2001 Holger Freyther <freyther@kde.org>
    SPDX-FileCopyrightText: 2002 Ellis Whitehead <ellis@kde.org>
    SPDX-FileCopyrightText: 2003 Andras Mantia <amantia@kde.org>
    SPDX-FileCopyrightText: 2005-2006 Hamish Rodda <rodda@kde.org>
    SPDX-FileCopyrightText: 2026 Kai Uwe Broulik <kde@broulik.de>

    SPDX-License-Identifier: LGPL-2.0-only
*/

#ifndef KRECENTFILESMODEL_H
#define KRECENTFILESMODEL_H

#include <QAbstractListModel>
#include <QUrl>

#include <kconfiggui_export.h>
#include <memory>

class KConfigGroup;
class KRecentFilesModelPrivate;

/*!
 * \class KRecentFilesModel
 * \inmodule KConfigGui
 *
 * \brief A list model of recently opened files.
 *
 * Call loadEntries to load the recent files list, saveEntries to save it
 * and call addUrl whenever your application opens a file.
 *
 * \since 6.34
 */
class KCONFIGGUI_EXPORT KRecentFilesModel : public QAbstractListModel
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(KRecentFilesModel)

public:
    /*!
     * Constructs a model with the specified parent.
     *
     * \a parent The parent of this model.
     */
    explicit KRecentFilesModel(QObject *parent = nullptr);

    ~KRecentFilesModel() override;

    /*!
     * \value TitleRole The title of the recent document, typically its filename
     * \value UrlRole The URL pointing to the document
     * \value MimeTypeNameRole The file's MIME type
     */
    enum Roles {
        TitleRole = Qt::UserRole + 1,
        UrlRole,
        MimeTypeNameRole,
    };
    Q_ENUM(Roles)

    /*!
     * Returns the maximum of items in the recent files list.
     */
    int maxItems() const;

    /*!
     * Sets the maximum of items in the recent files list.
     * The default for this value is 10 set in the constructor.
     *
     * If this value is lesser than the number of items currently
     * in the recent files list the last items are deleted until
     * the number of items are equal to the new maximum.
     *
     * Negative values will be normalized to 0.
     */
    void setMaxItems(int maxItems);

    /*!
     * Loads the recent files entries from a given KConfigGroup object
     */
    void loadEntries(const KConfigGroup &config);

    /*!
     * Saves the current recent files entries to a given KConfigGroup object.
     */
    void saveEntries(const KConfigGroup &config);

    /*!
     * Add URL to the recent files list.
     *
     * \a url The URL of the file
     * \a name The user visible pretty name that appears before the URL
     * \a mimeType The MIME type of the file, if known
     *
     * \note URLs corresponding to local files in the temporary directory
     * (see QDir::tempPath()) are automatically ignored by this method.
     */
    Q_INVOKABLE void addUrl(const QUrl &url, const QString &name = QString(), const QString &mimeType = QString());

    /*!
     * Remove URL at index
     *
     * \param index The index of the URL to be removed
     */
    Q_INVOKABLE void removeAt(const QModelIndex &index);

    /*!
     * Remove an URL from the recent files list.
     *
     * \a url The URL of the file
     */
    Q_INVOKABLE void removeUrl(const QUrl &url);

    /*!
     * Find the index of a given URL
     *
     * \param url The URL
     */
    Q_INVOKABLE QModelIndex indexOfUrl(const QUrl &url) const;

    /*!
     * Clears the recent files model.
     */
    Q_INVOKABLE void clear();

    /*!
     * Retrieve a list of all URLs in the recent files list.
     */
    QList<QUrl> urls() const;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

Q_SIGNALS:
    /*!
     * Emitted when maxItems changed
     */
    void maxItemsChanged(int maxItems);

private:
    std::unique_ptr<KRecentFilesModelPrivate> const d_ptr;
};

#endif // KRECENTFILESMODEL_H

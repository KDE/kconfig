/*
 * SPDX-FileCopyrightText: 2026 Kai Uwe Broulik <kde@broulik.de>
 *
 * SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#include <QDir>
#include <QStandardPaths>
#include <QTest>

#include <KConfig>
#include <KConfigGroup>
#include <KRecentFilesModel>
#include <KSharedConfig>

static QString homeDisplayPath()
{
#ifdef Q_OS_WINDOWS
    return QDir::toNativeSeparators(QDir::homePath());
#else
    return QStringLiteral("~");
#endif
}

class KRecentFilesModelTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase();

    void testInitialState();
    void testAdd();
    void testAddWithTitle();
    void testAddWithMimeType();
    void testAddTemp();
    void testClear();
    void testUrls();
    void testAddAlreadyInList();
    void testRemoveExcessItems();
    void testRemove();
    void testRemoveAt();
    void testIndexOfUrl();
    void testSaveAndLoadEntries();
};

void KRecentFilesModelTest::initTestCase()
{
    QStandardPaths::setTestModeEnabled(true);
}

void KRecentFilesModelTest::testInitialState()
{
    KRecentFilesModel model(nullptr);
    QCOMPARE(model.maxItems(), 10);
    QCOMPARE(model.rowCount(), 0);
    QVERIFY(model.urls().isEmpty());
}

void KRecentFilesModelTest::testAdd()
{
    const QUrl url = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/kde.txt"));

    KRecentFilesModel model(nullptr);
    model.addUrl(url);

    QCOMPARE(model.rowCount(), 1);
    QCOMPARE(model.urls().count(), 1);
    QCOMPARE(model.urls().constFirst(), url);
    const QModelIndex index = model.index(0);
    QCOMPARE(index.data(KRecentFilesModel::UrlRole).toUrl(), url);
    QCOMPARE(index.data(KRecentFilesModel::TitleRole).toString(), QStringLiteral("kde.txt"));
    QCOMPARE(index.data(KRecentFilesModel::MimeTypeNameRole).toString(), QStringLiteral("text/plain"));
    // Might not have icon theme on CI, so not testing DecorationRole.
    QCOMPARE(index.data(Qt::DisplayRole).toString(), QStringLiteral("kde.txt @ %1").arg(homeDisplayPath()));
}

void KRecentFilesModelTest::testAddWithTitle()
{
    const QUrl url = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/kde.txt"));

    KRecentFilesModel model(nullptr);
    model.addUrl(url, QStringLiteral("KDE Home"));

    QCOMPARE(model.rowCount(), 1);
    QCOMPARE(model.urls().count(), 1);
    QCOMPARE(model.urls().constFirst(), url);
    const QModelIndex index = model.index(0);
    QCOMPARE(index.data(KRecentFilesModel::UrlRole).toUrl(), url);
    QCOMPARE(index.data(KRecentFilesModel::TitleRole).toString(), QStringLiteral("KDE Home"));
    QCOMPARE(index.data(KRecentFilesModel::MimeTypeNameRole).toString(), QStringLiteral("text/plain"));
    QCOMPARE(index.data(Qt::DisplayRole).toString(), QStringLiteral("KDE Home @ %1").arg(homeDisplayPath()));
}

void KRecentFilesModelTest::testAddWithMimeType()
{
    const QUrl url = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/kde.foo"));

    KRecentFilesModel model(nullptr);
    model.addUrl(url, QString(), QStringLiteral("image/png"));

    QCOMPARE(model.rowCount(), 1);
    QCOMPARE(model.urls().count(), 1);
    QCOMPARE(model.urls().constFirst(), url);
    const QModelIndex index = model.index(0);
    QCOMPARE(index.data(KRecentFilesModel::UrlRole).toUrl(), url);
    QCOMPARE(index.data(KRecentFilesModel::TitleRole).toString(), QStringLiteral("kde.foo"));
    QCOMPARE(index.data(KRecentFilesModel::MimeTypeNameRole).toString(), QStringLiteral("image/png"));
    QCOMPARE(index.data(Qt::DisplayRole).toString(), QStringLiteral("kde.foo @ %1").arg(homeDisplayPath()));
}

void KRecentFilesModelTest::testAddTemp()
{
    const QUrl url = QUrl::fromLocalFile(QDir::tempPath() + QStringLiteral("/kde.txt"));

    KRecentFilesModel model(nullptr);
    model.addUrl(url);

    // Files in temp are ignored.
    QCOMPARE(model.rowCount(), 0);
    QCOMPARE(model.urls().count(), 0);
}

void KRecentFilesModelTest::testClear()
{
    KRecentFilesModel model(nullptr);
    model.addUrl(QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/kde.txt")));
    QCOMPARE(model.rowCount(), 1);

    model.clear();
    QCOMPARE(model.rowCount(), 0);
    QVERIFY(model.urls().isEmpty());
}

void KRecentFilesModelTest::testUrls()
{
    const QUrl kde = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/kde.txt"));
    const QUrl foo = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/foo.txt"));
    const QUrl bar = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/bar.txt"));

    KRecentFilesModel model(nullptr);
    model.addUrl(kde);
    model.addUrl(foo);
    model.addUrl(bar);

    QCOMPARE(model.rowCount(), 3);

    // Most recently added URL is first.
    QCOMPARE(model.index(0).data(KRecentFilesModel::UrlRole).toUrl(), bar);
    QCOMPARE(model.index(1).data(KRecentFilesModel::UrlRole).toUrl(), foo);
    QCOMPARE(model.index(2).data(KRecentFilesModel::UrlRole).toUrl(), kde);

    const QList<QUrl> urlList = model.urls();
    QCOMPARE(urlList.size(), 3);
    QCOMPARE(urlList.at(0), bar);
    QCOMPARE(urlList.at(1), foo);
    QCOMPARE(urlList.at(2), kde);
}

void KRecentFilesModelTest::testAddAlreadyInList()
{
    const QUrl kde = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/kde.txt"));
    const QUrl foo = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/foo.txt"));
    const QUrl bar = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/bar.txt"));

    KRecentFilesModel model(nullptr);
    model.addUrl(kde);
    model.addUrl(foo);
    model.addUrl(bar);
    QCOMPARE(model.rowCount(), 3);

    model.addUrl(kde);
    QCOMPARE(model.rowCount(), 3);
    QCOMPARE(model.index(0).data(KRecentFilesModel::UrlRole).toUrl(), kde);
    QCOMPARE(model.index(1).data(KRecentFilesModel::UrlRole).toUrl(), bar);
    QCOMPARE(model.index(2).data(KRecentFilesModel::UrlRole).toUrl(), foo);

    model.addUrl(foo);
    QCOMPARE(model.rowCount(), 3);
    QCOMPARE(model.index(0).data(KRecentFilesModel::UrlRole).toUrl(), foo);
    QCOMPARE(model.index(1).data(KRecentFilesModel::UrlRole).toUrl(), kde);
    QCOMPARE(model.index(2).data(KRecentFilesModel::UrlRole).toUrl(), bar);
}

void KRecentFilesModelTest::testRemoveExcessItems()
{
    const QUrl kde = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/kde.txt"));
    const QUrl foo = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/foo.txt"));
    const QUrl bar = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/bar.txt"));

    KRecentFilesModel model(nullptr);
    model.addUrl(kde);
    model.addUrl(foo);
    model.addUrl(bar);
    QCOMPARE(model.rowCount(), 3);

    model.setMaxItems(2);
    QCOMPARE(model.maxItems(), 2);
    QCOMPARE(model.rowCount(), 2);
    // Oldest url was removed.
    QCOMPARE(model.index(0).data(KRecentFilesModel::UrlRole).toUrl(), bar);
    QCOMPARE(model.index(1).data(KRecentFilesModel::UrlRole).toUrl(), foo);
}

void KRecentFilesModelTest::testRemove()
{
    const QUrl kde = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/kde.txt"));
    const QUrl foo = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/foo.txt"));

    KRecentFilesModel model(nullptr);
    model.addUrl(kde);
    model.addUrl(foo);
    QCOMPARE(model.rowCount(), 2);

    model.removeUrl(kde);
    QCOMPARE(model.rowCount(), 1);
    QCOMPARE(model.index(0).data(KRecentFilesModel::UrlRole).toUrl(), foo);

    // Removing a non-existent URL should do nothing.
    model.removeUrl(kde);
    QCOMPARE(model.rowCount(), 1);
}

void KRecentFilesModelTest::testRemoveAt()
{
    const QUrl kde = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/kde.txt"));
    const QUrl foo = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/foo.txt"));
    const QUrl bar = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/bar.txt"));

    KRecentFilesModel model(nullptr);
    model.addUrl(kde);
    model.addUrl(foo);
    model.addUrl(bar);
    QCOMPARE(model.rowCount(), 3);

    model.removeAt(model.index(1, 0));
    QCOMPARE(model.rowCount(), 2);
    QCOMPARE(model.index(0).data(KRecentFilesModel::UrlRole).toUrl(), bar);
    QCOMPARE(model.index(1).data(KRecentFilesModel::UrlRole).toUrl(), kde);

    model.removeAt(QModelIndex());
    QCOMPARE(model.rowCount(), 2);
}

void KRecentFilesModelTest::testIndexOfUrl()
{
    const QUrl kde = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/kde.txt"));
    const QUrl foo = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/foo.txt"));

    KRecentFilesModel model(nullptr);
    model.addUrl(kde);
    model.addUrl(foo);

    QModelIndex idx = model.indexOfUrl(foo);
    QVERIFY(idx.isValid());
    QCOMPARE(idx.row(), 0);

    idx = model.indexOfUrl(kde);
    QVERIFY(idx.isValid());
    QCOMPARE(idx.row(), 1);

    QVERIFY(!model.indexOfUrl(QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/does-not-exist.txt"))).isValid());
}

void KRecentFilesModelTest::testSaveAndLoadEntries()
{
    auto config = KSharedConfig::openConfig(QStringLiteral("krecentfilesmodeltest"), KConfig::NoGlobals);

    const QUrl kde = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/kde.txt"));
    const QUrl foo = QUrl::fromLocalFile(QDir::homePath() + QStringLiteral("/foo.txt"));

    {
        KRecentFilesModel model;
        model.addUrl(kde, QStringLiteral("KDE"));
        model.addUrl(foo, QStringLiteral("Foo"));

        KConfigGroup group = config->group(QStringLiteral("RecentFiles"));
        model.saveEntries(group);
        config->sync();
    }

    {
        KRecentFilesModel model;
        KConfigGroup group = config->group(QStringLiteral("RecentFiles"));
        model.loadEntries(group);

        QCOMPARE(model.rowCount(), 2);
        QCOMPARE(model.index(0).data(KRecentFilesModel::UrlRole).toUrl(), foo);
        QCOMPARE(model.index(0).data(KRecentFilesModel::TitleRole).toString(), QStringLiteral("Foo"));
        QCOMPARE(model.index(1).data(KRecentFilesModel::UrlRole).toUrl(), kde);
        QCOMPARE(model.index(1).data(KRecentFilesModel::TitleRole).toString(), QStringLiteral("KDE"));
    }
}

QTEST_MAIN(KRecentFilesModelTest)

#include "krecentfilesmodeltest.moc"

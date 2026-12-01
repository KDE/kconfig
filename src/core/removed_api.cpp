/*
 *  This file is part of the KDE libraries
 *  SPDX-FileCopyrightText: 2026 Nicolas Fella <nicolas.fella@gmx.de>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */

#define KCONFIGCORE_BUILD_REMOVED_API

#include "kconfiggroup.h"

QString KConfigGroup::readEntry(const char *key, const QString &aDefault) const
{
    return readEntry(QAnyStringView(key), aDefault);
}

QString KConfigGroup::readEntry(const QString &key, const QString &aDefault) const
{
    return readEntry(QAnyStringView(key), aDefault);
}

QVariant KConfigGroup::readEntry(const char *key, const QVariant &aDefault) const
{
    return readEntry(QAnyStringView(key), aDefault);
}

QVariant KConfigGroup::readEntry(const QString &key, const QVariant &aDefault) const
{
    return readEntry(QAnyStringView(key), aDefault);
}

QString KConfigGroup::readEntry(const char *key, const char *aDefault) const
{
    return readEntry(QAnyStringView(key), aDefault);
}

QString KConfigGroup::readEntry(const QString &key, const char *aDefault) const
{
    return readEntry(QAnyStringView(key), aDefault);
}

QVariantList KConfigGroup::readEntry(const char *key, const QVariantList &aDefault) const
{
    return readEntry(QAnyStringView(key), aDefault);
}

QVariantList KConfigGroup::readEntry(const QString &key, const QVariantList &aDefault) const
{
    return readEntry(QAnyStringView(key), aDefault);
}

QStringList KConfigGroup::readEntry(const char *key, const QStringList &aDefault) const
{
    return readEntry(QAnyStringView(key), aDefault);
}

QStringList KConfigGroup::readEntry(const QString &key, const QStringList &aDefault) const
{
    return readEntry(QAnyStringView(key), aDefault);
}

QStringList KConfigGroup::readXdgListEntry(const QString &key, const QStringList &aDefault) const
{
    return readXdgListEntry(QAnyStringView(key), aDefault);
}

QStringList KConfigGroup::readXdgListEntry(const char *key, const QStringList &aDefault) const
{
    return readXdgListEntry(QAnyStringView(key), aDefault);
}

QString KConfigGroup::readPathEntry(const QString &pKey, const QString &aDefault) const
{
    return readPathEntry(QAnyStringView(pKey), aDefault);
}

QString KConfigGroup::readPathEntry(const char *key, const QString &aDefault) const
{
    return readPathEntry(QAnyStringView(key), aDefault);
}

QStringList KConfigGroup::readPathEntry(const QString &pKey, const QStringList &aDefault) const
{
    return readPathEntry(QAnyStringView(pKey), aDefault);
}

QStringList KConfigGroup::readPathEntry(const char *key, const QStringList &aDefault) const
{
    return readPathEntry(QAnyStringView(key), aDefault);
}

QString KConfigGroup::readEntryUntranslated(const QString &pKey, const QString &aDefault) const
{
    return readEntryUntranslated(QAnyStringView(pKey), aDefault);
}

QString KConfigGroup::readEntryUntranslated(const char *key, const QString &aDefault) const
{
    return readEntryUntranslated(QAnyStringView(key), aDefault);
}

QVariant KConfigGroup::convertToQVariant(const char *pKey, const QByteArray &value, const QVariant &aDefault)
{
    return convertToQVariant(QAnyStringView(pKey), value, aDefault);
}

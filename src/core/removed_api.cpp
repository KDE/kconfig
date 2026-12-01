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

QVariant KConfigGroup::readEntryUntranslated(const QString &key, const QVariant &aDefault) const
{
    return readEntryUntranslated(QAnyStringView(key), aDefault);
}

QVariant KConfigGroup::readEntryUntranslated(const char *key, const QVariant &aDefault) const
{
    return readEntryUntranslated(QAnyStringView(key), aDefault);
}

QStringList KConfigGroup::readXdgListEntryUntranslated(const QString &pKey, const QStringList &aDefault) const
{
    return readXdgListEntryUntranslated(QAnyStringView(pKey), aDefault);
}

QStringList KConfigGroup::readXdgListEntryUntranslated(const char *key, const QStringList &aDefault) const
{
    return readXdgListEntryUntranslated(QAnyStringView(key), aDefault);
}

void KConfigGroup::writeEntry(const char *key, const QVariant &value, WriteConfigFlags pFlags)
{
    writeEntry(QAnyStringView(key), value, pFlags);
}

void KConfigGroup::writeEntry(const QString &key, const QVariant &value, WriteConfigFlags flags)
{
    writeEntry(QAnyStringView(key), value, flags);
}

void KConfigGroup::writeEntry(const char *key, const QString &value, WriteConfigFlags flags)
{
    writeEntry(QAnyStringView(key), value.toUtf8(), flags);
}

void KConfigGroup::writeEntry(const QString &key, const QString &value, WriteConfigFlags flags)
{
    writeEntry(QAnyStringView(key), value, flags);
}

void KConfigGroup::writeEntry(const QString &key, const QByteArray &value, WriteConfigFlags pFlags)
{
    writeEntry(QAnyStringView(key), value, pFlags);
}

void KConfigGroup::writeEntry(const char *key, const QByteArray &value, WriteConfigFlags pFlags)
{
    writeEntry(QAnyStringView(key), value, pFlags);
}

void KConfigGroup::writeEntry(const QString &key, const char *value, WriteConfigFlags pFlags)
{
    writeEntry(QAnyStringView(key), value, pFlags);
}

void KConfigGroup::writeEntry(const char *key, const char *value, WriteConfigFlags pFlags)
{
    writeEntry(QAnyStringView(key), value, pFlags);
}

void KConfigGroup::writeEntry(const QString &key, const QStringList &value, WriteConfigFlags pFlags)
{
    writeEntry(QAnyStringView(key), value, pFlags);
}

void KConfigGroup::writeEntry(const char *key, const QStringList &value, WriteConfigFlags pFlags)
{
    writeEntry(QAnyStringView(key), value, pFlags);
}

void KConfigGroup::writeEntry(const QString &key, const QVariantList &value, WriteConfigFlags pFlags)
{
    writeEntry(QAnyStringView(key), value, pFlags);
}

void KConfigGroup::writeEntry(const char *key, const QVariantList &value, WriteConfigFlags pFlags)
{
    writeEntry(QAnyStringView(key), value, pFlags);
}

void KConfigGroup::revertToDefault(const QString &key, WriteConfigFlags pFlag)
{
    revertToDefault(QAnyStringView(key), pFlag);
}
void KConfigGroup::revertToDefault(const char *key, WriteConfigFlags pFlag)
{
    revertToDefault(QAnyStringView(key), pFlag);
}

bool KConfigGroup::hasDefault(const QString &key) const
{
    return hasDefault(QAnyStringView(key));
}

bool KConfigGroup::hasDefault(const char *key) const
{
    return hasDefault(QAnyStringView(key));
}

bool KConfigGroup::isEntryImmutable(const QString &key) const
{
    return isEntryImmutable(QAnyStringView(key));
}

bool KConfigGroup::isEntryImmutable(const char *key) const
{
    return isEntryImmutable(QAnyStringView(key));
}

bool KConfigGroup::hasKey(const QString &key) const
{
    return hasKey(QAnyStringView(key));
}

bool KConfigGroup::hasKey(const char *key) const
{
    return hasKey(QAnyStringView(key));
}

void KConfigGroup::deleteEntry(const QString &pKey, WriteConfigFlags pFlags)
{
    deleteEntry(QAnyStringView(pKey), pFlags);
}

void KConfigGroup::deleteEntry(const char *key, WriteConfigFlags pFlags)
{
    deleteEntry(QAnyStringView(key), pFlags);
}

void KConfigGroup::writePathEntry(const QString &pKey, const QStringList &value, WriteConfigFlags pFlags)
{
    writePathEntry(QAnyStringView(pKey), value, pFlags);
}

void KConfigGroup::writePathEntry(const char *key, const QStringList &value, WriteConfigFlags pFlags)
{
    writePathEntry(QAnyStringView(key), value, pFlags);
}

void KConfigGroup::writePathEntry(const QString &pKey, const QString &path, WriteConfigFlags pFlags)
{
    writePathEntry(QAnyStringView(pKey), path, pFlags);
}

void KConfigGroup::writePathEntry(const char *key, const QString &path, WriteConfigFlags pFlags)
{
    writePathEntry(QAnyStringView(key), path, pFlags);
}

void KConfigGroup::writeXdgListEntry(const QString &pKey, const QStringList &value, WriteConfigFlags pFlags)
{
    writeXdgListEntry(QAnyStringView(pKey), value, pFlags);
}

void KConfigGroup::writeXdgListEntry(const char *key, const QStringList &value, WriteConfigFlags pFlags)
{
    writeXdgListEntry(QAnyStringView(key), value, pFlags);
}

QVariant KConfigGroup::convertToQVariant(const char *pKey, const QByteArray &value, const QVariant &aDefault)
{
    return convertToQVariant(QAnyStringView(pKey), value, aDefault);
}

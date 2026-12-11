// SPDX-License-Identifier: GPL-3.0-only
/*
 *  AstoCraft - Minecraft Launcher
 *  Copyright (C) 2026 AstoCraft Contributors
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "CredentialStore.h"

#include <QCryptographicHash>
#include <QRegularExpression>
#include <QUrl>

QString MemoryCredentialBackend::name() const
{
    return QStringLiteral("memory");
}

bool MemoryCredentialBackend::isPersistent() const
{
    return false;
}

bool MemoryCredentialBackend::store(const QString& key, const QByteArray& secret, QString* error)
{
    Q_UNUSED(error)
    m_data.insert(key, secret);
    return true;
}

std::optional<QByteArray> MemoryCredentialBackend::load(const QString& key, QString* error)
{
    Q_UNUSED(error)
    auto it = m_data.constFind(key);
    if (it == m_data.constEnd())
        return std::nullopt;
    return it.value();
}

bool MemoryCredentialBackend::remove(const QString& key, QString* error)
{
    Q_UNUSED(error)
    m_data.remove(key);
    return true;
}

CredentialStore& CredentialStore::instance()
{
    static CredentialStore store;
    return store;
}

CredentialStore::CredentialStore() : m_backend(createPlatformCredentialBackend())
{
    if (!m_backend) {
        m_backend = std::make_unique<MemoryCredentialBackend>();
    }
}

QString CredentialStore::accountKey(const QString& profileId, const QString& accountType, const QString& authUrl)
{
    QString type = accountType.isEmpty() ? QStringLiteral("unknown") : accountType;
    // Keep the key human-readable and free of characters that platform stores dislike.
    type.remove(QRegularExpression(QStringLiteral("[^a-z0-9_-]")));
    if (type.isEmpty())
        type = QStringLiteral("unknown");

    QString key = QStringLiteral("account/%1/%2").arg(type, profileId);
    if (!authUrl.isEmpty()) {
        const QByteArray digest = QCryptographicHash::hash(authUrl.toUtf8(), QCryptographicHash::Sha256).toHex().left(12);
        key += QLatin1Char('/') + QString::fromLatin1(digest);
    }
    return key;
}

void CredentialStore::setBackend(std::unique_ptr<CredentialBackend> backend)
{
    if (backend) {
        m_backend = std::move(backend);
    }
}

CredentialBackend& CredentialStore::backend() const
{
    return *m_backend;
}

bool CredentialStore::isPersistent() const
{
    return m_backend->isPersistent();
}

bool CredentialStore::store(const QString& key, const QByteArray& secret, QString* error)
{
    if (key.isEmpty()) {
        if (error)
            *error = QStringLiteral("empty credential key");
        return false;
    }
    return m_backend->store(key, secret, error);
}

std::optional<QByteArray> CredentialStore::load(const QString& key, QString* error)
{
    if (key.isEmpty())
        return std::nullopt;
    return m_backend->load(key, error);
}

bool CredentialStore::remove(const QString& key, QString* error)
{
    if (key.isEmpty())
        return false;
    return m_backend->remove(key, error);
}

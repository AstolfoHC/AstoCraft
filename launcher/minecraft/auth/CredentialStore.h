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

#pragma once

#include <QByteArray>
#include <QHash>
#include <QString>

#include <memory>
#include <optional>

/*!
 * Storage backend for secret material (account tokens).
 *
 * Implementations must never write secrets to logs or plaintext files.
 * On platforms without a secure store, the launcher falls back to
 * MemoryCredentialBackend, which does not survive a restart.
 */
class CredentialBackend {
   public:
    virtual ~CredentialBackend() = default;

    /// Human-readable backend name (e.g. "libsecret", "wincred", "keychain").
    virtual QString name() const = 0;
    /// Whether stored secrets survive an application restart.
    virtual bool isPersistent() const = 0;

    virtual bool store(const QString& key, const QByteArray& secret, QString* error = nullptr) = 0;
    virtual std::optional<QByteArray> load(const QString& key, QString* error = nullptr) = 0;
    virtual bool remove(const QString& key, QString* error = nullptr) = 0;
};

/*!
 * Non-persistent backend used for tests and as a fallback when the platform
 * has no secure credential store. Secrets live only in this process.
 */
class MemoryCredentialBackend final : public CredentialBackend {
   public:
    QString name() const override;
    bool isPersistent() const override;
    bool store(const QString& key, const QByteArray& secret, QString* error = nullptr) override;
    std::optional<QByteArray> load(const QString& key, QString* error = nullptr) override;
    bool remove(const QString& key, QString* error = nullptr) override;

   private:
    QHash<QString, QByteArray> m_data;
};

/*!
 * Process-wide access to the platform credential store.
 *
 * Account tokens are stored under a key derived from the account identity
 * (see accountKey()) so that no secret has to be written to accounts.json.
 */
class CredentialStore {
   public:
    static CredentialStore& instance();

    /*!
     * Builds the storage key for an account.
     * @param profileId Minecraft profile ID
     * @param accountType "msa", "elyby", "custom" or "offline"
     * @param authUrl authlib-injector URL (custom accounts only)
     */
    static QString accountKey(const QString& profileId, const QString& accountType, const QString& authUrl = {});

    /// Replaces the backend (used by tests).
    void setBackend(std::unique_ptr<CredentialBackend> backend);
    CredentialBackend& backend() const;
    bool isPersistent() const;

    bool store(const QString& key, const QByteArray& secret, QString* error = nullptr);
    std::optional<QByteArray> load(const QString& key, QString* error = nullptr);
    bool remove(const QString& key, QString* error = nullptr);

   private:
    CredentialStore();
    Q_DISABLE_COPY_MOVE(CredentialStore)

    std::unique_ptr<CredentialBackend> m_backend;
};

/// Implemented once per platform (CredentialStore_{linux,windows,macos}.cpp).
std::unique_ptr<CredentialBackend> createPlatformCredentialBackend();

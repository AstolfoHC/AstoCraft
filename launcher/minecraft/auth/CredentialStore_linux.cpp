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

#include <QString>

#ifdef ASTOCRAFT_HAVE_LIBSECRET

// GLib/GIO headers (pulled in by libsecret) clash with Qt's keywords macros.
#undef signals
#undef slots
#include <libsecret/secret.h>

namespace {

const SecretSchema* accountSchema()
{
    static const SecretSchema* schema = [] {
        auto* s = new SecretSchema{};
        s->name = "com.astolfo.astocraft.Account";
        s->flags = SECRET_SCHEMA_NONE;
        s->attributes[0].name = "account";
        s->attributes[0].type = SECRET_SCHEMA_ATTRIBUTE_STRING;
        return s;
    }();
    return schema;
}

QString takeError(GError* error)
{
    if (!error)
        return {};
    QString message = QString::fromUtf8(error->message);
    g_error_free(error);
    return message;
}

class SecretServiceBackend final : public CredentialBackend {
   public:
    QString name() const override { return QStringLiteral("libsecret"); }
    bool isPersistent() const override { return true; }

    bool store(const QString& key, const QByteArray& secret, QString* error) override
    {
        GError* gerror = nullptr;
        const bool ok = secret_password_store_sync(accountSchema(), SECRET_COLLECTION_DEFAULT, "AstoCraft account token",
                                                   secret.constData(), nullptr, &gerror, "account",
                                                   key.toUtf8().constData(), nullptr);
        if (!ok && error) {
            *error = takeError(gerror);
        } else if (gerror) {
            g_error_free(gerror);
        }
        return ok;
    }

    std::optional<QByteArray> load(const QString& key, QString* error) override
    {
        GError* gerror = nullptr;
        gchar* password =
            secret_password_lookup_sync(accountSchema(), nullptr, &gerror, "account", key.toUtf8().constData(), nullptr);
        if (gerror) {
            if (error)
                *error = takeError(gerror);
            return std::nullopt;
        }
        if (!password)
            return std::nullopt;
        QByteArray result(password);
        secret_password_free(password);
        return result;
    }

    bool remove(const QString& key, QString* error) override
    {
        GError* gerror = nullptr;
        const bool ok = secret_password_clear_sync(accountSchema(), nullptr, &gerror, "account", key.toUtf8().constData(),
                                                   nullptr);
        if (gerror) {
            const bool notFound = g_error_matches(gerror, SECRET_ERROR, SECRET_ERROR_NO_SUCH_OBJECT);
            const QString message = takeError(gerror);
            if (notFound)
                return true;
            if (error)
                *error = message;
            return false;
        }
        return ok;
    }
};

}  // namespace

std::unique_ptr<CredentialBackend> createPlatformCredentialBackend()
{
    return std::make_unique<SecretServiceBackend>();
}

#else

std::unique_ptr<CredentialBackend> createPlatformCredentialBackend()
{
    // Built without libsecret: secrets stay in memory for this session only.
    return std::make_unique<MemoryCredentialBackend>();
}

#endif

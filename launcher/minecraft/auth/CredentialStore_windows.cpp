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

#include <windows.h>
#include <wincred.h>

namespace {

QString targetName(const QString& key)
{
    return QStringLiteral("AstoCraft/") + key;
}

QString takeError(DWORD code)
{
    if (code == ERROR_NOT_FOUND)
        return {};
    wchar_t* buffer = nullptr;
    const DWORD size = FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
                                         FORMAT_MESSAGE_IGNORE_INSERTS,
                                     nullptr, code, 0, reinterpret_cast<wchar_t*>(&buffer), 0, nullptr);
    QString message = size ? QString::fromWCharArray(buffer, static_cast<int>(size)).trimmed()
                           : QStringLiteral("Windows error %1").arg(code);
    if (buffer)
        LocalFree(buffer);
    return message;
}

class WinCredBackend final : public CredentialBackend {
   public:
    QString name() const override { return QStringLiteral("wincred"); }
    bool isPersistent() const override { return true; }

    bool store(const QString& key, const QByteArray& secret, QString* error) override
    {
        CREDENTIALW cred{};
        const std::wstring target = targetName(key).toStdWString();
        cred.Type = CRED_TYPE_GENERIC;
        cred.TargetName = const_cast<LPWSTR>(target.c_str());
        cred.CredentialBlobSize = static_cast<DWORD>(secret.size());
        cred.CredentialBlob = reinterpret_cast<LPBYTE>(const_cast<char*>(secret.constData()));
        cred.Persist = CRED_PERSIST_LOCAL_MACHINE;
        const std::wstring user = L"AstoCraft";
        cred.UserName = const_cast<LPWSTR>(user.c_str());
        const BOOL ok = CredWriteW(&cred, 0);
        if (!ok && error)
            *error = takeError(GetLastError());
        return ok;
    }

    std::optional<QByteArray> load(const QString& key, QString* error) override
    {
        PCREDENTIALW cred = nullptr;
        if (!CredReadW(targetName(key).toStdWString().c_str(), CRED_TYPE_GENERIC, 0, &cred)) {
            const DWORD code = GetLastError();
            if (code != ERROR_NOT_FOUND && error)
                *error = takeError(code);
            return std::nullopt;
        }
        QByteArray result(reinterpret_cast<const char*>(cred->CredentialBlob), static_cast<int>(cred->CredentialBlobSize));
        CredFree(cred);
        return result;
    }

    bool remove(const QString& key, QString* error) override
    {
        if (CredDeleteW(targetName(key).toStdWString().c_str(), CRED_TYPE_GENERIC, 0))
            return true;
        const DWORD code = GetLastError();
        if (code == ERROR_NOT_FOUND)
            return true;
        if (error)
            *error = takeError(code);
        return false;
    }
};

}  // namespace

std::unique_ptr<CredentialBackend> createPlatformCredentialBackend()
{
    return std::make_unique<WinCredBackend>();
}

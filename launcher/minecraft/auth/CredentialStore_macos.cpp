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

#include <Security/Security.h>

namespace {

QString takeError(OSStatus status)
{
    CFStringRef message = SecCopyErrorMessageString(status, nullptr);
    QString result;
    if (message) {
        const CFIndex length = CFStringGetLength(message);
        const CFIndex size = CFStringGetMaximumSizeForEncoding(length, kCFStringEncodingUTF8) + 1;
        QByteArray buffer(static_cast<int>(size), '\0');
        if (CFStringGetCString(message, buffer.data(), size, kCFStringEncodingUTF8))
            result = QString::fromUtf8(buffer.constData());
        CFRelease(message);
    } else {
        result = QStringLiteral("Keychain error %1").arg(status);
    }
    return result;
}

CFStringRef toCFString(const QString& value)
{
    return CFStringCreateWithCharacters(kCFAllocatorDefault, reinterpret_cast<const UniChar*>(value.utf16()),
                                        static_cast<CFIndex>(value.size()));
}

CFMutableDictionaryRef baseQuery(const QString& key)
{
    CFMutableDictionaryRef query = CFDictionaryCreateMutable(kCFAllocatorDefault, 0, &kCFTypeDictionaryKeyCallBacks,
                                                             &kCFTypeDictionaryValueCallBacks);
    CFDictionaryAddValue(query, kSecClass, kSecClassGenericPassword);
    CFDictionaryAddValue(query, kSecAttrService, CFSTR("com.astolfo.astocraft"));
    CFStringRef account = toCFString(key);
    CFDictionaryAddValue(query, kSecAttrAccount, account);
    CFRelease(account);
    return query;
}

class KeychainBackend final : public CredentialBackend {
   public:
    QString name() const override { return QStringLiteral("keychain"); }
    bool isPersistent() const override { return true; }

    bool store(const QString& key, const QByteArray& secret, QString* error) override
    {
        CFMutableDictionaryRef query = baseQuery(key);
        CFDataRef data = CFDataCreate(kCFAllocatorDefault, reinterpret_cast<const UInt8*>(secret.constData()),
                                      static_cast<CFIndex>(secret.size()));
        CFMutableDictionaryRef updateDict = CFDictionaryCreateMutable(
            kCFAllocatorDefault, 1, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
        CFDictionaryAddValue(updateDict, kSecValueData, data);

        OSStatus status = SecItemUpdate(query, updateDict);
        if (status == errSecItemNotFound) {
            CFDictionaryAddValue(query, kSecValueData, data);
            status = SecItemAdd(query, nullptr);
        }

        CFRelease(updateDict);
        CFRelease(data);
        CFRelease(query);

        if (status != errSecSuccess) {
            if (error)
                *error = takeError(status);
            return false;
        }
        return true;
    }

    std::optional<QByteArray> load(const QString& key, QString* error) override
    {
        CFMutableDictionaryRef query = baseQuery(key);
        CFDictionaryAddValue(query, kSecReturnData, kCFBooleanTrue);
        CFDictionaryAddValue(query, kSecMatchLimit, kSecMatchLimitOne);
        CFTypeRef result = nullptr;
        const OSStatus status = SecItemCopyMatching(query, &result);
        CFRelease(query);
        if (status == errSecItemNotFound)
            return std::nullopt;
        if (status != errSecSuccess) {
            if (error)
                *error = takeError(status);
            return std::nullopt;
        }
        CFDataRef data = static_cast<CFDataRef>(result);
        QByteArray out(reinterpret_cast<const char*>(CFDataGetBytePtr(data)), static_cast<int>(CFDataGetLength(data)));
        CFRelease(data);
        return out;
    }

    bool remove(const QString& key, QString* error) override
    {
        CFMutableDictionaryRef query = baseQuery(key);
        const OSStatus status = SecItemDelete(query);
        CFRelease(query);
        if (status == errSecSuccess || status == errSecItemNotFound)
            return true;
        if (error)
            *error = takeError(status);
        return false;
    }
};

}  // namespace

std::unique_ptr<CredentialBackend> createPlatformCredentialBackend()
{
    return std::make_unique<KeychainBackend>();
}

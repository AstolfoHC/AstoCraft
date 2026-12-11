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

#include <QTest>

#include <minecraft/auth/CredentialStore.h>

class CredentialStoreTest : public QObject {
    Q_OBJECT
   private slots:

    void init()
    {
        // Never touch the real OS keychain from automated tests.
        CredentialStore::instance().setBackend(std::make_unique<MemoryCredentialBackend>());
    }

    void test_StoreLoadRoundtrip()
    {
        auto& store = CredentialStore::instance();
        const QString key = CredentialStore::accountKey(QString(32, 'a'), "msa");
        const QByteArray secret = R"({"msa":{"token":"secret"}})";

        QString error;
        QVERIFY2(store.store(key, secret, &error), qPrintable(error));

        error.clear();
        const auto loaded = store.load(key, &error);
        QVERIFY2(loaded.has_value(), qPrintable(error));
        QCOMPARE(*loaded, secret);
    }

    void test_LoadMissingReturnsNullopt()
    {
        auto& store = CredentialStore::instance();
        QVERIFY(!store.load(CredentialStore::accountKey(QString(32, 'b'), "msa")).has_value());
    }

    void test_Remove()
    {
        auto& store = CredentialStore::instance();
        const QString key = CredentialStore::accountKey(QString(32, 'c'), "elyby");
        QVERIFY(store.store(key, "token"));
        QVERIFY(store.remove(key));
        QVERIFY(!store.load(key).has_value());
    }

    void test_MemoryBackendIsNotPersistent()
    {
        QVERIFY(!CredentialStore::instance().isPersistent());
    }

    void test_AccountKeyIsStableAndDistinct()
    {
        const QString profile = QString(32, 'd');
        const QString a = CredentialStore::accountKey(profile, "msa");
        const QString b = CredentialStore::accountKey(profile, "msa");
        QCOMPARE(a, b);

        QVERIFY(a != CredentialStore::accountKey(profile, "elyby"));
        QVERIFY(a != CredentialStore::accountKey(QString(32, 'e'), "msa"));

        // Custom servers with the same profile ID must not collide.
        const QString customA = CredentialStore::accountKey(profile, "custom", "https://a.example/");
        const QString customB = CredentialStore::accountKey(profile, "custom", "https://b.example/");
        QVERIFY(customA != customB);
        QCOMPARE(customA, CredentialStore::accountKey(profile, "custom", "https://a.example/"));
    }

    void test_AccountKeyContainsNoUnsafeCharacters()
    {
        const QString key = CredentialStore::accountKey(QString(32, 'f'), "custom", "https://example.com/path?q=1");
        QVERIFY(!key.contains(QLatin1Char(' ')));
        QVERIFY(!key.contains(QLatin1Char(':')));
        QVERIFY(!key.contains(QLatin1Char('?')));
        QVERIFY(key.startsWith(QLatin1String("account/")));
    }

    void test_EmptyKeyRejected()
    {
        auto& store = CredentialStore::instance();
        QString error;
        QVERIFY(!store.store(QString(), "data", &error));
        QVERIFY(!error.isEmpty());
        QVERIFY(!store.load(QString()).has_value());
    }
};

QTEST_GUILESS_MAIN(CredentialStoreTest)

#include "CredentialStore_test.moc"

# Account Manager

AstoCraft's account system builds on Prism Launcher's authentication
framework, with offline-profile support ported from Freesm Launcher.

## 1. Account types

| Type | Provider | Authentication |
| --- | --- | --- |
| `msa` | Microsoft | OAuth2 device flow → Xbox Live → XSTS → Minecraft services |
| `offline` | none | local username only, explicitly unauthenticated |

Offline profiles are first-class: AstoCraft does not require a Microsoft
account that owns Minecraft before creating one (the guard Prism shows was
removed, as in Freesm Launcher). They are always labelled **Offline** in the
account list and the instance header.

## 2. Microsoft authentication

Implemented with documented Microsoft endpoints
(`login.microsoftonline.com/consumers/oauth2/v2.0/*`):

1. **OAuth2 device code**: the user is shown a code and a browser URL; the
   launcher polls the token endpoint.
2. **Xbox user token**.
3. **Xbox XSTS authorization** (targeting `rp://api.minecraftservices.com/`).
4. **Minecraft launcher login** → Minecraft access token.
5. **Entitlements**: verifies game ownership.
6. **Profile**: profile name/ID, then skin.

No authentication result is ever fabricated: an account is marked valid only
after every step succeeds. Refresh tokens renew sessions and expired tokens go
through the same step chain. The public Microsoft OAuth client ID is inherited
from upstream (`Launcher_MSA_CLIENT_ID`); it is not a secret.

## 3. Offline profiles

Ported from Freesm Launcher:

- `AccountListPage`: the "you must own Minecraft" guard was removed.
- `LaunchController::decideLaunchMode()`: an explicit offline launch (the
  "Launch Offline" action or `--offline`) is honoured, and an offline account
  with no owning account launches directly offline instead of falling back to
  demo mode.
- The profile ID is the standard offline UUID (`OfflinePlayer:<name>`); no
  Microsoft identity is impersonated.
- Offline profiles provide no ownership proof: online-mode servers will reject
  them. AstoCraft does not bypass online authentication or ownership checks.

## 4. Secure token storage

AstoCraft never writes tokens to `accounts.json` or logs.

- **`CredentialStore`** (`launcher/minecraft/auth/CredentialStore.*`) stores
  secret blobs in the operating system credential store:
  - Linux: Secret Service via libsecret (`libsecret` backend),
  - Windows: Credential Manager (`wincred`),
  - macOS: Keychain (`Security.framework`).
- `accounts.json` keeps only non-secret metadata (profile, type, client ID,
  entitlement, active flag).
- Keys are derived from public identity fields:
  `account/<type>/<profileId>`.
- **Migration**: existing `accounts.json` files containing plaintext tokens
  are migrated on first start: tokens move to the credential store and the
  file is rewritten without them. If secure storage is unavailable the file is
  left untouched (never destroying the only copy) and a warning is logged.
- **Fallback**: without a secure store (e.g. headless Linux without a Secret
  Service), secrets live in memory for the session only. AstoCraft never
  silently degrades to plaintext.
- Deleting an account deletes its stored credentials.
- `launcher/minecraft/auth/Redact.h` redacts authentication payloads from
  debug logs.

## 5. Configuration keys

| CMake variable | Meaning |
| --- | --- |
| `Launcher_MSA_CLIENT_ID` | public Microsoft OAuth client ID (inherited default) |
| `Launcher_CURSEFORGE_API_KEY` | CurseForge API key (empty by default) |

Never commit real secrets. They are passed at build time or through CI
secrets.

## 6. Testing

- `tests/CredentialStore_test.cpp` covers the storage API and key derivation
  with the in-memory backend (the real OS keychain is never touched).
- Authentication flows are tested with mocked providers; automated tests never
  use real credentials.

## 7. Known limitations

- The Microsoft client ID is a public upstream identifier; AstoCraft has no
  Azure application registration of its own yet.
- Linux Secret Service depends on a running keyring daemon.
- Ely.by / custom authlib-injector accounts from Freesm Launcher are **not**
  part of the Prism-based AstoCraft build; only Microsoft and offline accounts
  are supported.

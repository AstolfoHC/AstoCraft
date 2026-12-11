# Security Policy

## Supported versions

| Version | Supported |
| --- | --- |
| latest stable release | yes |
| development builds | best effort |

## Reporting a vulnerability

Please **do not** open a public issue for security problems.

Report privately via GitHub's *Report a vulnerability* security advisory
feature on https://github.com/AstolfoHC/AstoCraft, or contact the maintainer
listed in `docs/MAINTAINERS.md` through the repository.

Include:

- affected version/commit and platform,
- a description and reproduction steps,
- impact assessment (what an attacker could do),
- any suggested fix.

You can expect an acknowledgement within a few days. Once a fix is ready we
coordinate disclosure with you.

## Scope notes

- Account tokens and OAuth flows are sensitive: never paste tokens in reports.
- Offline profiles are explicitly unauthenticated and are not a security
  boundary; skipping online authentication on online servers is not a
  vulnerability of the launcher.
- Third-party service issues (Microsoft, Mojang, Modrinth, CurseForge,
  Ely.by) should be reported to those services.

## Design commitments

- No telemetry or hidden analytics.
- HTTPS for all network communication.
- Credentials in the OS credential store, never in logs or plaintext config.
- Updates are verified before they are ever executed.

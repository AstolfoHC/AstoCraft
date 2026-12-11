# Contributing to AstoCraft

Thanks for helping! AstoCraft is a C++/Qt fork of Prism
Launcher. Please read this before opening a change.

## Ways to contribute

- Bug reports with clear reproduction steps and logs (redact tokens!).
- Fixes and features in C++/Qt, packaging, CI or documentation.
- Testing on Windows, Linux and macOS.

## Development workflow

1. Fork the repository and create a topic branch from `develop`.
2. Keep commits focused and use conventional-style messages
   (`fix(accounts): ...`, `feat(ui): ...`, `docs: ...`).
3. Build and test locally:
   ```bash
   git submodule update --init --recursive
   cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
   cmake --build build
   ctest --test-dir build --output-on-failure
   ```
4. Open a pull request against `develop` describing the change, the tests run
   and any platform caveats.

## Rules

- Keep upstream attribution and SPDX headers intact.
- New files: `SPDX-License-Identifier: GPL-3.0-only` where the file is yours.
- Never commit credentials, tokens, API keys or personal data.
- Don't reformat unrelated code; follow the style of the surrounding file.
- Document user-visible changes in `CHANGELOG.md`.
- Significant upstream divergences get a note in `docs/ARCHITECTURE.md`.

## Testing

- New logic needs a test in `tests/` (Qt Test based).
- Authentication tests must use mocked providers; never real accounts.
- UI changes should be checked with both AstoCraft Dark and Light themes.

## Upstreams

`upstream-prism` (and `upstream-freesm`, used as a source for account features)
are configured in maintainer clones. Do not blindly merge them; cherry-pick and
adapt, documenting significant divergences.

## License

By contributing you agree that your changes are licensed under
`GPL-3.0-only`, the license of the project.

# Autobuild Auth Test Suite

A single Geode C++ project containing local authentication-security test scenarios for a mod
owned by the developer. It logs expected behavior for API, website, local-key, Discord,
email/Gmail, token, license, offline, signature, and session scenarios.

## Platform build workflow

The GitHub Actions workflow at `.github/workflows/multi-platform.yml` builds separate packages
for the Geode targets currently exposed by the official Geode build action:

- Windows x64 (`Win64`)
- macOS (`MacOS`)
- iOS (`iOS`)
- Android ARM32 (`Android32`)
- Android ARM64 (`Android64`)

To run it, push this project to a GitHub repository, then open **Actions → Build Geode mod
(multi-platform) → Run workflow**. It also runs on pushes and pull requests. Each platform's
`.geode` package is uploaded as a separate workflow artifact for 14 days.

### Linux note

Linux is used as a CI runner for the Android cross-builds, but the official Geode build action's
published target list does not include a native Linux Geometry Dash mod target. Therefore this
project does not claim to produce a Linux `.geode` package.

## Local builds

Install the Geode CLI and the SDK/toolchain for the target platform, then use the documented
Geode CLI build command. For Android, install the matching Android binaries and build with
`geode build -p android32` or `geode build -p android64`. Other targets should be built using
the corresponding Geode-supported environment and target configuration.

## What this project currently does

The C++ source is a local scenario logger. It does not hook or patch another mod, forge
production API responses, connect to Gmail/Discord, or grant production access. It is not a
universal key bypass. To test the real Autobuild flow, connect it to a development-only test
endpoint after confirming the actual verification protocol. Keep production secrets on the
server.

## Files

- `mod.json` — Geode metadata
- `CMakeLists.txt` — Geode CMake project
- `.github/workflows/multi-platform.yml` — CI matrix for supported Geode targets
- `src/main.cpp` — local scenario runner

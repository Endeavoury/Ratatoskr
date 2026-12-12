# Binding packaging and release metadata

ACTIVE ROLE: binding-implementer

Read AGENTS.md, the active skill and its required contracts. Work from
/mnt/development/Codex/Ratatoskr at baseline c1b900a. Scope is the release
1.0.11 request. Package IDs Ratatoskr.Core and Ratatoskr.DNS. Preserve current
assembly names, namespaces and public ABI. Keep npm @ratatoskr/core.

Sole writer for both NuGet csproj files, .github/workflows/package.yml and
.github/workflows/bindings.yml, and version metadata files in bindings/node
(package.json and package-lock.json), Python (_version.py and test_native.py),
Java (pom.xml and NativeDnsIntegrationTest.java), Kotlin (pom.xml), Rust
(Cargo.toml and Cargo.lock), Lua (rename versioned rockspec and update tag),
Dart (pubspec.yaml), Ruby (ratatoskr.gemspec), conanfile.py and
packaging/arch/PKGBUILD. Explicit release staging ownership for these files.
Adjust exact native-version expectations for the bump without weakening
checks. For reusable Kotlin CI, let committed POM versions apply. Existing
PyPI smoke runs on preview wheels whose package version has a suffix but
native version has only the numeric components. Keep this compatible.

Update NuGet release job asset names, nuspec dependency verification and
publisher names. Investigate hosted create-release failures at runs
48957803001 and 48957280165 in parallel with orchestrator. Fix the confirmed
failure if in package.yml; coordinate with orchestrator. Metadata applies to
stable 1.0.11 and derived prereleases. Do not write docs, native files, or
perform remote writes. Report a candidate promptly for validation and write
binding-report.md and completion-report.md in the assignment workspace.
Requested gpt-5.6-terra low per policy, actual inherited route unverified.

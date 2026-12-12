# Binding packaging candidate for 1.0.11

Scope is the assigned package metadata, two binding workflow files, and
existing native-version assertions. Baseline is
`c1b900a692cc8cf77d82fa274f05d26cd9ab8209`. The current NuGet IDs are
`Ratatoskr.Core` and `Ratatoskr.DNS`. The DNS package depends on the core
package at the matching release version. Existing assembly identities,
managed namespaces, and native ABI 1 are preserved. npm keeps
`@ratatoskr/core` and packages version 1.0.11. The committed versions of the
other package sources and lockfiles match the release version.

GitHub check annotations for runs 48957803001 and 48957280165 reported that
missing preview tags belonged to another commit. The REST commit endpoint
for the missing `v0.1.0-ci.24` returns HTTP 422 with a JSON error.
The workflow now relies on the exact Git ref lookup, which returns status 2
for no matching tag. It accepts that state for preview creation, checks the
authenticated commit SHA if the tag exists, and propagates transport errors.

| Check | Result |
| --- | --- |
| Product metadata | `python tools/validate_release.py 1.0.11` passed across 13 sources |
| Workflow syntax | actionlint passed for package.yml and bindings.yml, filtering only the previously documented unsupported `concurrency.queue` key |
| Release workflow branches | Seven local fixtures passed for absent ref, matching ref, mismatch, unresolved commit, transport failure, stable creation, and retry |
| Native and Python | Release CTest passed 7/7. Python binding tests passed 8/8 with the 1.0.11 native library |
| NuGet package validation | Release workflow pack and metadata checks succeeded for both archives. Installed `Ratatoskr.DNS` from the local feed and verified transitive core resolution and bundled Linux x64 ABI 1. .NET tests passed 15/15 |
| npm | npm test passed. Packed `@ratatoskr/core@1.0.11`, checked its manifest and bundled Linux x64 library, and loaded ABI 1 in an isolated install |
| Maven | Java install and Kotlin verify succeeded on the Maven Temurin 22 container at version 1.0.11 |
| Scope | `git diff --check` passed, with all candidate changes restricted to assigned files |

The isolated NuGet shape check used test data for the five runtimes other
than Linux x64. Hosted multi-platform packaging and registry publication
require the orchestrator's release run. All local validation files are in
ignored `build/release-1.0.11-binding-qa/`. No remote writes were made.

## Key candidate revisions

| Path | SHA-256 |
| --- | --- |
| `.github/workflows/package.yml` | `8b96805cfa6f25ac76094af947785136e16aca694003be1bb04974313c57359b` |
| `.github/workflows/bindings.yml` | `957c8e1269c309656b3b0bd40c13beeec4133f5a2acd038ba7da1a5c407ca76e` |
| `bindings/dotnet/src/Ratatoskr/Ratatoskr.csproj` | `b3a7da5acd1c98ccf3aed5959b4c79c86f1bdbf16f232c1d747229d1cf708e4e` |
| `bindings/dotnet/src/Ratatoskr.Compatibility/Ratatoskr.Compatibility.csproj` | `5fe541878fc3218d394e7457111cf5f2dd1a8f505323ee60d28b4a0d3555028e` |

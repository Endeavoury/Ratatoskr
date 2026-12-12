# Release 1.0.11 compatibility review

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | release-1.0.11-compatibility |
| Workflow ID | release-1.0.11 |
| Target | component/release-1.0.11 |
| Owner role | compatibility-reviewer/compatibility |
| Status | APPROVED |
| Revision | 1 |
| Source artifacts | Baseline `c1b900a692cc8cf77d82fa274f05d26cd9ab8209` and the input table in [G12](reviews/g12.md) |
| Assumptions | Hosted packaging and external publication occur after local candidate acceptance |
| Open questions | No blocking compatibility questions |
| Limitations | Independent execution used Linux x64 and a local NuGet feed. Hosted platforms and registry writes remain unverified |

## Compatibility determination

- Native ABI, exports and source contracts. The only modified public header
  changes the three numeric product version macros to `1.0.11`. ABI 1, all
  header declarations, ownership and protocol code are unchanged. The native
  shared library retains SONAME `libratatoskr.so.1`. The native implementer
  recorded all 67 baseline ELF exports in the candidate.
- NuGet package identity. The intentional package-reference migration replaces
  `Endeavoury.DNS.Client` with `Ratatoskr.DNS` and uses `Ratatoskr.Core` for the
  canonical SDK. The compatibility package depends on the new Core package.
  Managed assembly identities `DNS.Client` and `Endeavoury.Ratatoskr`,
  namespaces and .NET 8 target remain unchanged. The migration guide identifies
  the new package references and required version.
- Version and release routing. The release guard passed for all 13 metadata
  sources at `1.0.11`. The Lua rockspec filename and source tag match.
  Java and Python assertions continue to check the native product version.
  npm keeps `@ratatoskr/core` and its matching lockfile. CI uses the checked-in
  Maven versions. The stable workflow still requires a matching existing tag.
- The previous hosted preview failure misinterpreted an absent tag as a
  conflicting commit. The candidate looks up the exact tag ref, distinguishes
  missing refs from git transport failures, and compares any existing tag with
  the release commit. The package checks and registry publication gates still
  precede external delivery.
- Release documentation and package catalog use the new IDs. The previously
  staged package-catalog template supplies the catalog route required by the
  Pages staging script. Existing source naming and unchanged npm identity
  are described accurately.

## Verification

- Independently ran the release guard, workflow lint and `git diff --check`.
  Actionlint excluded only its unsupported `concurrency.queue` syntax check.
- Independently ran native CTest 7/7 and Python integration tests 8/8. The CLI
  printed `ratos 1.0.11`, and the ELF SONAME remained 1.
- Built both actual NuGet packages with the Linux x64 runtime. Inspected
  `Ratatoskr.DNS.nuspec` for `Ratatoskr.Core` at version `1.0.11`. Restored
  a fresh consumer solely from that local feed and verified both managed
  assembly identities and ABI 1 from the bundled library.
- Exercised six branches of the exact GitHub release shell against mocked
  commands with no remote writes. Covered missing, matching and conflicting
  preview tags, git transport failure, matching stable tag and stable collision.
  Public git read verified missing exact refs return status 2.
- Orchestrator evidence also records six-RID package layout verification and
  15 managed tests. Binding implementer evidence records Java/Kotlin and
  packaging checks. The hosted release matrix and actual registry delivery
  are outside this G12 approval.

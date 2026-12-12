# Release workflow implementation

| Field | Value |
| --- | --- |
| Workflow | master-package-delivery |
| Assignment | binding-implementer/release-pipeline |
| Disposition | READY_FOR_REVIEW |
| Baseline | d9852dd666696ebe05990f4488e81cd34b66c187 |

## Candidate

| Path | SHA-256 |
| --- | --- |
| `.github/workflows/package.yml` | `cf8e218f387dd9cd55178cebdced2501d2ac569d0d8ac572449db9b59c2577a2` |
| `.github/workflows/ci.yml` | `31662a920c95821723272813fa4931336b587629f30f9d64ecf667b05d989bba` |
| `.github/workflows/bindings.yml` | `4c1ab346ead08a2d8800c4dd5f8b222243c14af73784af85d5b42c0824bd0f9f` |
| `tools/validate_release.py` | `945fb2eedea3af291aa4800600d1312cbf53c8f9c4c4bc92011a9b1a87fa88d0` |

A push to `master` builds a numbered prerelease against the pushed commit and makes
it available on GitHub after package assembly and reusable CI pass. A matching
stable tag builds the committed version. A manual run builds artifacts by default,
with an explicit PyPI option available from master. Registry-enabled push jobs
publish the exact assets from the corresponding GitHub Release. Release recovery
preserves uploaded assets and replaces incomplete uploads. NuGet retries ignore
duplicate package versions. npm retries check the registry's stored tarball
integrity, and PyPI retries skip existing filenames.

The six runtime builds serve NuGet, npm, Java, and Python. Linux native assets
build against glibc 2.28 on the matching architecture. The wheel job runs
`auditwheel repair --plat auto` so both Linux architectures receive publishable
tags based on binary inspection. Maven artifacts use the release version, while
the crate, gem, and auxiliary source archive retain committed package metadata.
The validator discovers the Lua rockspec for the committed product version.

## Evidence

- Actionlint passed all workflow files with its unsupported `concurrency.queue`
  field warning suppressed. GitHub documents the queue option.
- Release metadata shell rehearsals passed for master, stable tag, and dispatch
  paths and rejected mismatched and malformed tags. A temporary version bump
  validated 0.1.1 with the renamed Lua rockspec, then rejected the old version.
- Stubbed GitHub CLI and npm steps covered prerelease creation, exact stable tag,
  different commit rejection, existing release, draft recovery, claimed npm
  version with matching integrity, mismatched integrity, and retryable lookup
  paths. Stubs made zero remote writes.
- Orchestrator rehearsal covered host CTest 7/7, x64 manylinux CTest 7/7, .NET
  compatibility tests 15/15, matching NuGet dependency versions, the installed
  NuGet ABI, and loading the native ABI from the installed npm archive.
- Auditwheel transformed wheels with true x64 and cross-compiled aarch64 Linux
  builds. Twine strict validation passed six wheels and one source archive.
  macOS and Windows wheel entries used layout fixtures in this rehearsal.

GitHub-hosted execution and credentialed publishing remain unverified. An older
failed npm run replayed after a newer run can update the mutable npm dist-tag
if that older package version has never been published. The guide provides
immutable exact-version installation commands.

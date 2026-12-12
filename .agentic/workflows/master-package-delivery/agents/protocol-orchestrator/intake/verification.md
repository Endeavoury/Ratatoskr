# Release verification

Baseline commit d9852dd666696ebe05990f4488e81cd34b66c187.
Candidate file digests are recorded in the corresponding independent reviews.
The requested and actual orchestrator model and effort are recorded under
completion. Package builds and tools used ignored directories under `build/`.

| Check | Result |
| --- | --- |
| Release entry points | Seven executions of the workflow's version step covered master push, stable tag, manual defaults and valid input, mismatched versions, and a generated preview tag. All selected or rejected the expected versions. |
| GitHub Actions syntax | actionlint 1.7.12 passed with only its unsupported `concurrency.queue` diagnostic ignored. The key is documented by GitHub. |
| Pipeline dependencies | Static assertions checked the master trigger, exact publication gate jobs, six native RIDs, and per-publisher permissions. |
| Native and .NET | Host Linux release CTest 7/7, AlmaLinux 8 manylinux container CTest 7/7, and Linux .NET compatibility tests 15/15. |
| NuGet | Ran the workflow's pack and layout checks for both packages. The Linux x64 and ARM64 entries contained actual shared libraries. Windows and macOS entries used layout fixtures. A separate local feed test restored the compatibility package and loaded ABI 1 from its canonical NuGet dependency with no shared-library override. |
| npm | Packed a preview tarball and installed it in an empty consumer directory. It loaded ABI 1 from the bundled Linux x64 library. |
| PyPI | Built all six wheel layouts and an sdist. Auditwheel repaired real x64 and cross-compiled aarch64 Linux ELF files to manylinux wheels. The installed x64 wheel passed 8/8 tests, and Twine strict checked seven distributions. macOS and Windows wheel inputs were layout fixtures. |

The full GitHub-hosted matrix, remote release creation, and authenticated registry
uploads are outside the local rehearsal. Registry credentials and account setup
remain prerequisites for a live run. No remote writes took place.

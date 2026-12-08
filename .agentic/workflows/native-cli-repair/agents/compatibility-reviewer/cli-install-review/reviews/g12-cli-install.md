# G12 CLI installation compatibility review

| Field | Value |
| --- | --- |
| Template version | 1 |
| Artifact | native-cli-repair-g12 |
| Workflow | native-cli-repair |
| Target | Unix shared CLI installation |
| Owner | compatibility-reviewer/cli-install-review |
| Status | APPROVED |
| Baseline | Git 525512ecea2226bf729337ee04b2ea9e54fd245f |
| Candidate | `cli/CMakeLists.txt` Git blob `c5c3e296ef96d2676cb0ee7db2a719f4a0399c7f` |
| Source evidence | [Implementation report](../../../c-protocol-implementer/unix-install/implementation-report.md) |
| Open questions | None |
| Limitations | Linux runtime; macOS and Windows source inspection |

## Gate identity

- Gate G12 applies to compatibility of the installed CLI.
- The CLI author is c-protocol-implementer/unix-install. The reviewer is compatibility-reviewer/cli-install-review, Codex agent `/root/native_tests`. The reviewer authored the separate test registration proposal and did not edit the CLI installation change under review.
- Requested model and effort were gpt-5.6-sol and medium. Effective inherited Codex settings and usage were unavailable.
- Commands ran from `/mnt/development/Codex/Ratatoskr` in isolated `build/native-repair-compat-*` directories.

## Evidence

| Criterion | Check | Result |
| --- | --- | --- |
| Shareable relative installation | GNU 16.2.1, CMake 4.5.1, Release, shared-only. Configured `tools/commands` and `shared assets/lib64`, installed out of tree with a space in the prefix, and then moved the whole prefix. | The existing loopback UDP/TCP integration passed with both loader environment variables unset. `ratos --version` printed `ratos 0.1.0`. |
| Explicit packager paths | Configured two `CMAKE_INSTALL_RPATH` entries and inspected the installed CLI with `readelf -d`. | Both entries remain in order. The CLI then searches `$ORIGIN/../../shared assets/lib64`. The revision resolves the review finding that the initial candidate replaced those entries. |
| Fixed absolute library directory | Configured an absolute `CMAKE_INSTALL_LIBDIR` in the build tree and installed the executable under a different prefix. | The existing loopback integration passed. The installed RUNPATH contains the fixed library directory. |
| Static and other platforms | Built and installed `RATOS_BUILD_SHARED=OFF` on Linux. Inspected candidate platform guards and macOS loader token. | Static-only loopback integration passed and dynamic dependencies contain no Ratatoskr DSO. Windows is outside the added block. The macOS shared CLI uses `@loader_path`. |
| ABI and source interface | Built baseline and revised Linux Release shared libraries. Compared defined dynamic symbol names and types with `nm -D --defined-only --format=posix` and inspected both dynamic tables. Inspected candidate source delta. | Symbol lists match and both SONAMEs are `libratatoskr.so.1`. No header, CLI argument handling, library source, protocol rules or binding changes are present in the CLI installation proposal. |

## Disposition

APPROVED for the pinned candidate. The appended search path adds local library resolution to the Unix shared CLI while preserving existing explicitly configured search paths. Existing ABI and application interfaces require no migration or version bump. Route to the orchestrator for scoped final acceptance.

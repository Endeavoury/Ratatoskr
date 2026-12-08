# G7 test registration review

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | native-cli-repair-g7-harness-review |
| Workflow ID | native-cli-repair |
| Target | Native CTest registration |
| Owner | protocol-test-engineer/harness-review |
| Status | APPROVED |
| Baseline | Git 525512ecea2226bf729337ee04b2ea9e54fd245f |
| Candidate | tests/CMakeLists.txt SHA-256 b28c60b72c8bcc07125f0f2e476aa4e275e0a49fa953df4ea4b539101fea0e2e |
| Source report | [Native test report](../../native-tests/test-report.md), SHA-256 9a63648e0ecea956ceb15d995567919114676a0353f35f7d996120fadbbfc792 |
| Open questions | None for the Linux harness |
| Limitations | Independent execution on Linux with GNU 16.2.1 and CMake 4.5.1 |

## Gate identity

- G7 applies to the scoped test harness and registration change.
- The harness author was protocol-test-engineer/native-tests, agent `/root/native_tests`.
- The reviewer was protocol-test-engineer/harness-review, agent `/root/unix_docs`. The reviewer authored the separate README candidate and had no authorship of the reviewed harness, inputs, expectations, or source report.
- Review date 2026-12-08.
- Requested model and effort were gpt-5.6-terra and medium. The actual inherited model and effort were unavailable.

## Evidence and checks

| Criterion | Observed result |
| --- | --- |
| Release compiles and runs the assertions | An independent clean GNU Release build in `build/native-cli-harness-review` passed 7 of 7 tests. Its compile database puts `-UNDEBUG` after `-DNDEBUG` for all four assert-based binaries. Each references `__assert_fail`. |
| CTest discovers the prior Unix limits suite | CTest's JSON listing includes `ratos_dns_g7_configured_limits_rereview_tests` with a 10-second timeout. The suite passed during the standard CTest run. |
| Expectations and production inputs are preserved | The diff against the baseline under `tests`, `src`, and `include` contains only the test CMake registration. The configured-limits source matches the author report at SHA-256 e4be9f0ec24fa0e09010bfac0145c901edf1732d3acffe90b4ed1309f387744d. `git diff --check -- tests/CMakeLists.txt` passed. |
| Platform scoping is explicit | Test options are directory-scoped and select `/UNDEBUG` for the MSVC frontend. The POSIX suite is conditional on `UNIX`. The author report contains independent build contexts and a Clang-cl preprocessing probe. This review did not execute on macOS or Windows. |

## Disposition

APPROVED for the named harness revision. Return to the protocol-orchestrator for the remaining scoped review.

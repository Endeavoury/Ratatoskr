# Native test execution report

| Field | Value |
| --- | --- |
| Artifact | native-cli-repair-test-report |
| Workflow | native-cli-repair |
| Owner | protocol-test-engineer/native-tests |
| Status | READY_FOR_REVIEW |
| Baseline | Git 525512ecea2226bf729337ee04b2ea9e54fd245f |
| Candidate | `tests/CMakeLists.txt` SHA-256 `b28c60b72c8bcc07125f0f2e476aa4e275e0a49fa953df4ea4b539101fea0e2e` |
| Source evidence | Prior DNS G7 configured-limits review at revision 1a371fe8083e72304740d983dcb7f9f6033b6b7f |
| Open questions | None for test execution |
| Limitations | Linux builds only. Clang-cl flag semantics confirmed by preprocessing. |

The baseline Release test compiler flags included `-DNDEBUG`. The test executables used `assert` for both comparisons and API calls. The baseline `ratos_dns_tests` binary had no `__assert_fail` reference. The candidate uses `/UNDEBUG` on MSVC and `-UNDEBUG` for GNU-style builds inside the tests directory. GNU Release flags became `-O3 -DNDEBUG -UNDEBUG`. All four assertion-based Release binaries, `ratos_dns_tests`, `ratos_abi_tests`, `ratos_dns_g7_native_verification_tests`, and `ratos_dns_g7_configured_limits_rereview_tests`, referenced `__assert_fail` in `nm -u` output. The caller-driven suite continues to use its explicit check macro.

The prior G7 configured-limits regression suite now runs through CTest on Unix with a 10-second test timeout. Its forked UDP fixture uses loopback. The source remains at its baseline SHA-256 `e4be9f0ec24fa0e09010bfac0145c901edf1732d3acffe90b4ed1309f387744d`.

| Build directory | Configure options in addition to `-DRATOS_BUILD_TESTS=ON` | Compiler | CTest result |
| --- | --- | --- | --- |
| `build/native-repair-tests-debug` | `-DCMAKE_BUILD_TYPE=Debug` | GNU 16.2.1 | 7/7 |
| `build/native-repair-tests-release` | `-DCMAKE_BUILD_TYPE=Release -DCMAKE_EXPORT_COMPILE_COMMANDS=ON` | GNU 16.2.1 | 7/7 |
| `build/native-repair-tests-sanitize` | `-DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=clang -DRATOS_ENABLE_SANITIZERS=ON` | Clang 23.1.5 | 7/7 |

Each run used CMake 4.5.1 with `cmake -S . -B <directory>`, `cmake --build <directory> --parallel`, and `ctest --test-dir <directory> --output-on-failure`. A standalone Clang-cl preprocessing probe confirmed `/UNDEBUG` removed the preceding `/DNDEBUG`. `git diff --check -- tests/CMakeLists.txt` passed. Windows and macOS binaries were unavailable.

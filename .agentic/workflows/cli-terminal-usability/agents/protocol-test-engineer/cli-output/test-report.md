# CLI output integration report

| Field | Value |
| --- | --- |
| Artifact | cli-terminal-usability-test-report |
| Workflow | cli-terminal-usability |
| Owner | protocol-test-engineer/cli-output |
| Status | READY_FOR_REVIEW |
| Baseline | Git 90d9d1031bc8092c55d6b0e38a502b88b4db5ec7 |
| Candidate test | `tests/integration/dns_fixture_test.py` Git blob `457fe3728b0269321bcff9432af7d0ca2eaeacf4` |
| Candidate CLI | `cli/main.c` blob `d84837225b4deef991edf5de5aecb5552418c21c`, `cli/commands/dns.c` blob `c89c39308c4c0e0578b85ca61f95b8d0c64fb72d` |
| Source contract | [Request](../../../request.md) and [test assignment](../../protocol-orchestrator/intake/delegations/tests.md) |
| Limitation | Linux execution |

## CLI contract evidence

| Check | Expected observation |
| --- | --- |
| Plain results | Exit 0, answer text and newline on stdout, and empty stderr even when the response has an additional record. |
| JSON after UDP truncation | Exit 0 and complete baseline JSON object structure, with the answer `192.0.2.42` and the additional record `192.0.2.43` in DNS result order. |
| Table | Exit 0, empty stderr, query type, resolver and response code in the summary, one header, and the answer and additional rows in result order with TTLs 60 and 120. |
| Output conflict | Exit 2, empty stdout, both format flags in stderr. |
| Help | DNS help shows the table option and examples, and `ratos help dns` prints identical output. |
| Positional names | `ratos dns a a` sends the second token as the DNS name and prints its answer. |
| Plain NXDOMAIN | Exit 5, empty stdout, NXDOMAIN on stderr. |

The fixture binds ephemeral ports on loopback. It keeps the original truncated UDP response and its TCP answer, adds an additional DNS record after that answer, and supplies a separate empty UDP NXDOMAIN response. It reads complete framed TCP queries and bounds socket and process waits. The existing CTest entry runs the revised fixture.

## Validation

- GNU 16.2.1 Linux Release, CMake 4.5.1 and Python 3.14.10. `cmake -S . -B build/cli-terminal-tests-release -DCMAKE_BUILD_TYPE=Release -DRATOS_BUILD_TESTS=ON`, build, and CTest passed 7/7. The CLI integration passed 10 consecutive runs with `ctest --repeat until-fail:10 -R '^ratos_dns_udp_tcp_integration$'`.
- Clang 23.1.5 Linux Debug ASan/UBSan, with `-DRATOS_ENABLE_SANITIZERS=ON` in `build/cli-terminal-tests-sanitize`. Build and CTest passed 7/7.
- The fixture passed with `PYTHONOPTIMIZE=1` against the CLI installed to `build/cli-terminal-tests-release/stage`, with loader environment paths unset.
- A Release build of the exact baseline passed the revised plain and JSON checks. It then failed the table check with exit 2 and the expected unrecognized `--table` diagnostic.
- Python compilation and `git diff --check -- tests/integration/dns_fixture_test.py` passed. Windows and macOS binaries were unavailable.

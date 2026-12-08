# G7 CLI fixture review

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | cli-terminal-usability-g7-cli-output-review |
| Workflow ID | cli-terminal-usability |
| Target | CLI DNS CTest fixture |
| Owner | protocol-test-engineer/cli-output-review |
| Status | APPROVED |
| Baseline | Git 90d9d1031bc8092c55d6b0e38a502b88b4db5ec7 |
| Fixture | tests/integration/dns_fixture_test.py Git blob 457fe3728b0269321bcff9432af7d0ca2eaeacf4 |
| CLI inputs | cli/main.c Git blob d84837225b4deef991edf5de5aecb5552418c21c, cli/commands/dns.c Git blob c89c39308c4c0e0578b85ca61f95b8d0c64fb72d |
| Author evidence | [CLI output integration report](../../cli-output/test-report.md), SHA-256 b61749f1e44d98880300f7f80ac64356267798cc0136062d96ba051d3dd6b46b |
| Limitations | Independent Linux Release execution |

## Gate identity

- G7 applies to independent verification of the scoped CLI fixture.
- The author was protocol-test-engineer/cli-output, agent `/root/native_tests`.
- The reviewer was protocol-test-engineer/cli-output-review, agent `/root/unix_docs`. The reviewer authored the separate CLI documentation. This gate covers only the test fixture and its evidence.
- Review date 2026-12-09.
- Requested settings were gpt-5.6-terra and medium. The actual inherited runtime settings and usage were unavailable.

## Evidence and checks

| Criterion | Observed result |
| --- | --- |
| Preserve the original UDP-to-TCP success case | The existing UDP truncation and TCP answer sequence, including the answer address 192.0.2.42, remains. The fixture now also checks structured JSON and a second record in the additional section. |
| Protect plain and table stdout | The plain check requires exactly the answer line and empty stderr. The table check requires the summary, one header, and the complete answer and additional rows in result order with distinct TTLs. |
| Protect CLI diagnostics and discovery | The fixture checks the format conflict and NXDOMAIN exit status, empty stdout, and stderr text. The help alias must match the normal DNS help output. The type-named input check requires successful completion and the fixture answer. |
| Execute through normal CTest | Clean GNU 16.2.1 Linux Release with CMake 4.5.1 and Python 3.14.10 in `build/cli-terminal-fixture-review` passed 7 of 7 tests. Ten consecutive repeats of `ratos_dns_udp_tcp_integration` also passed. |
| Preserve scope and inputs | The fixture is the only test path modified. CTest registration and existing unit tests are untouched. Candidate Git blobs matched the packet and `git diff --check -- tests/integration/dns_fixture_test.py` passed. |

## Disposition

APPROVED for the named fixture. Return to the protocol-orchestrator for the remaining scoped reviews.

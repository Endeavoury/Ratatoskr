# G8 caller-driven DNS security disposition

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G8-CALLER-DRIVEN-REVIEW-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | Native DNS caller-driven query |
| Owner | security-reviewer/caller-driven-query-security-001 |
| Status | APPROVED for the scoped local G8 review |
| Revision | Local candidate rooted at Git `b310acdedcee93c8545b2180b5713355f6412a7a` with the exact current-file SHA-256 values below. |
| Source artifacts | Pinned inputs below and [security review](../security-review.md) |
| Assumptions | The caller supplies peer facts, controls transport, and serializes context and request access. |
| Open questions | G9 resource finding remains pending with the orchestrator and maintainer. |
| Limitations | Local source and existing Linux positive evidence. Windows clock behavior reviewed in source. |

## Gate identity

G8 applies to the caller-driven DNS request delta. Review date 2026-12-07. Reviewer `security-reviewer/caller-driven-query-security-001` (Codex `/root/dns_product_security`) is independent of `c-protocol-implementer/caller-driven-query-implementation-001`, `protocol-api-designer/caller-driven-query-001` and `protocol-test-engineer/caller-driven-query-native-tests-001`. The reviewer authored none of the implementation, design or test inputs. Codex Sol/high was requested. Actual runtime model, reasoning effort and usage are unknown.

## Exact inputs

| Input | SHA-256 |
| --- | --- |
| [Approved design](../../../protocol-api-designer/caller-driven-query-001/api-design.md) | `745d725174fbc430b5eb5bbb30557e0d6d6f4538103abef55a0ea47f874551de` |
| [Implementation report](../../../c-protocol-implementer/caller-driven-query-implementation-001/implementation-report.md) | `5e99882b1c0562d28e9490fdff080e9095c23df5e03b2c75e45eb3aaabcd682b` |
| [G7 implementation review](../../../protocol-test-engineer/caller-driven-query-native-tests-001/reviews/g7-caller-driven-query.md) | `c6fca8bacce95d96fb164912fccc6c2fb46e4f763f8dd5c9d7947c2267074d8f` |
| [G7 test report](../../../protocol-test-engineer/caller-driven-query-native-tests-001/test-report.md) | `1cfab20d3d4c987f9ad8736750e6127e0155b9e9260fa45ee8d5b5f2c4dca1b4` |
| `include/ratatoskr/dns.h` | `db2cdc1112845d3ab4c4a868c6b6ee05de7eda7b2a870d13ec0a70b8e17795ee` |
| `src/protocols/dns/dns_client.c` | `afe982c3765288464a09e0275513afef17b9955ca8a6f2c3d8377db363fb059c` |
| `src/protocols/dns/dns_internal.h` | `f74a24738f306dc2fe41d4a2d4dde71ec8265541b42a0d942cba7a8226cc25f5` |
| `src/protocols/dns/dns_clock.c` | `98d6e40f45d83ea0a57de6e92a3ce4e4a8a1c01a00a99a3cf1df49bacbf8a3e4` |
| `src/protocols/dns/CMakeLists.txt` | `ba241d5bd3f3ce407bcd5f40b38fe74259dfa42e396815a5a82f73f4317bacfc` |
| `src/protocols/dns/dns_parser.c` (reviewed correction baseline) | `296460011befc2cf52fe780e9e2e15a6f4ff186b7f1b9c7056ecace2e6ea2147` |
| `tests/dns/dns_caller_driven_tests.c` | `a43d7e00661f3ff8a7549ef84788133f3f4712e96de140df80b5f91575f33ec5` |
| `tests/CMakeLists.txt` | `42196af25a90d731de285ccbb09ae4a4e0e1461bde5cd34638bd91a45e849c4a` |

## Evidence and checks

| Criterion | Observed result | Limitation |
| --- | --- | --- |
| Bounded request, output and frame storage | Static checks traced validated query encoding, framed allocation, state-dependent borrowing, slot admission, terminal cleanup and configured inbound frame limits. | Allocation-failure paths and TCP connection-slot release assessed in source. |
| Deadline and empty input | Static inspection traced one monotonic comparison per finite operation, persistent deadline across fallback and empty-input short circuits after expiry. Positive execution covers explicit expiry, TCP feed at expiry and pending empty input. | Linux execution. Clock failure and empty input at expiry assessed in source. |
| Independent positive test artifact | **APPROVED** for the test and registration digests above as DNS-TEST-CALLER-DRIVEN-REVIEW-001. The checks run with `NDEBUG`, bound the fixture and cover the stated positive state and ownership transitions. The pinned one-request default makes post-timeout admission meaningful. | The test uses real-clock scheduling and leaves distinct connection-slot reuse, platform and broader ABI coverage to other evidence. |
| Local build evidence | Read ASan/UBSan compile flags and Debug CTest log (6/6). Read Release configuration, `NDEBUG` flags and the focused last log (1/1). The packet records the full Release run (6/6). | The reviewer did not execute a build or test run. |

## Disposition

**APPROVED for local G8 on the exact caller-driven candidate above.** No blocking finding within this scope. The independent test-artifact approval supplies review of the G7 author's new positive evidence. The orchestrator owns shared gate reflection. G9 stays blocked and deferred by the maintainer, and final acceptance still depends on it. [Security report and residual risks](../security-review.md), [G9 decision](../../../protocol-orchestrator/native-readiness-001/decisions/g9-deferral.md)

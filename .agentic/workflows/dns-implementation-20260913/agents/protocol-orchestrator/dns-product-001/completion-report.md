# Native DNS product completion

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-PRODUCT-001-COMPLETION |
| Workflow ID | dns-implementation-20260913 |
| Owner | protocol-orchestrator/dns-product-001 |
| Status | COMPLETE for the local Linux product. Formal workflow acceptance is BLOCKED. |
| Revision | Git b310acdedcee93c8545b2180b5713355f6412a7a plus exact reviewed source, test, and documentation digests |
| Limits | Linux x86-64 native build and runtime evidence. G9 and non-Linux runtime checks deferred. |

## Delivered

The Release build provides the native C library and `ratos dns` CLI. The blocking API supports configured resolvers, record types, and UDP-to-TCP fallback. The caller-driven A/IN API now returns transport-ready UDP or length-prefixed TCP query bytes with the same transaction ID, supports a monotonic deadline across fallback, and preserves cancellation, result ownership, and configured limits. The private parser correction restores protocol errors with no result on rejected echoed questions. ABI 1, all existing public layouts, and the Linux SONAME are preserved.

Local Release artifacts are in `build/release` and the staged CLI, libraries, public headers and CMake package in `build/product` under `/mnt/development/Codex/Ratatoskr-dns-implementation-20260913`. The installation was local and does not publish a release or create a pull request.

## Verification

- Release and Clang ASan/UBSan CTest each passed 6/6. The new public request test checks generated query bytes, ordinary UDP and TCP results, one-frame input consumption, expiry, slot reuse, cancellation and ownership. [Implementation report](../../c-protocol-implementer/caller-driven-query-implementation-001/implementation-report.md) · [Native verification](../../protocol-test-engineer/caller-driven-query-native-tests-001/test-report.md)
- The installed CLI and the baseline CLI loaded against the candidate library each passed the existing local UDP-to-TCP fixture. A C11 test built from the installed headers and shared library also passed. All baseline ELF export name/type pairs were retained and SONAME remains `libratatoskr.so.1`. [Linux compatibility report](../../compatibility-reviewer/caller-driven-query-compatibility-001/compatibility-report.md)
- Local security review approved the pinned implementation and independently verified the new test artifacts. Native documentation review approved the corrected DNS and ABI guides. [Security review](../../security-reviewer/caller-driven-query-security-001/reviews/g8-caller-driven-query.md) · [Documentation recheck](../../conformance-reviewer/caller-driven-query-doc-rereview-001/reviews/g13-caller-driven-query-rereview.md)

## Deferred checks and follow-up

The earlier record-target G9 failure under the 1024 MiB cap stays open and the full campaign is deferred. Non-Linux runtime and binding execution were outside the available native checks. Formal G12 remains blocked on release treatment of synchronous resource and unsupported-extension behavior. Full G14 remains blocked. [Release compatibility handoff](handoffs/release-compatibility.md)

Source changes and evidence are local and uncommitted. The orchestrator retained the existing runtime. Specialist reports record their requested settings and available runtime evidence.

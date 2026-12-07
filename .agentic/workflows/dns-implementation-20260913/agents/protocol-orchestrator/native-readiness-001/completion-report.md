# Native DNS resumption completion

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-NATIVE-READINESS-001-COMPLETION |
| Workflow ID | dns-implementation-20260913 |
| Target | Ratatoskr native DNS client |
| Owner | protocol-orchestrator/native-readiness-001, Codex /root |
| Status | COMPLETE for scoped coordination. Workflow BLOCKED. |
| Revision | Git b310acdedcee93c8545b2180b5713355f6412a7a plus parser SHA-256 296460011befc2cf52fe780e9e2e15a6f4ff186b7f1b9c7056ecace2e6ea2147 |
| Source artifacts | Maintainer decision, documentation reviews, native corrective validation, and compatibility assessment |
| Limitations | Local Linux x86-64 checks. No dedicated reproduction of the corrected exits. |

## Summary

Recorded the maintainer's native-only scope, existing DNS defaults and 1024 MiB cap, and G9 deferral. Updated DNS and ABI documentation and recorded independently identified gaps in the request API. Compatibility review found DNS-G12-001. A one-line private parser correction restored the protocol-error return without publishing a result. G7 and G8 independently approved that exact delta. The G12 reviewer confirmed the finding resolved and retained the supported Linux ABI 1 and SONAME evidence.

## Artifacts and evidence

- [Maintainer decision](decisions/g9-deferral.md) and [technical handoff](handoffs/native-request-contract.md).
- `docs/dns.md`, `docs/abi.md`, and the documented findings and correction records in the assigned author/reviewer workspaces.
- `src/protocols/dns/dns_parser.c` and the [implementation report](../../c-protocol-implementer/g12-sync-error-remediation-001/implementation-report.md).
- [Independent G7](../../protocol-test-engineer/g7-sync-error-review-001/reviews/g7-sync-error.md), [independent G8](../../security-reviewer/g8-sync-error-review-001/reviews/g8-sync-error.md), and [compatibility recheck](../../compatibility-reviewer/g12-sync-error-rereview-001/reviews/g12-sync-error-rereview.md).
- Workflow request, state, and closure of the resource-policy question. Changes and evidence are local in `/mnt/development/Codex/Ratatoskr-dns-implementation-20260913`.

The existing sanitizer build and five registered CTest checks passed on the correction. The G12 recheck also confirmed the baseline CLI passed its existing local UDP-to-TCP fixture against the corrected library. Source inspection established the behavior of the two corrected exits.

## Blockers and handoff

G9 remains applicable, deferred and blocked on the prior resource failure. The protocol API design owner and maintainer must disposition the request interface and deadline gaps before G13 can close. The remaining observable synchronous behavior changes require release treatment before formal G12 approval. G14 remains blocked. [Open technical handoff](handoffs/native-request-contract.md)

The next workflow owner is `protocol-api-designer` for the incremental request contract, with maintainer input for release treatment. Reviewers recorded their requested and observed model settings in their own completion artifacts. The existing orchestrator session was retained and exact runtime effort and usage were unavailable.

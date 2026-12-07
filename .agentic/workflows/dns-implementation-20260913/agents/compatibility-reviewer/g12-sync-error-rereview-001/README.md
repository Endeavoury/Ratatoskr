# Native DNS synchronous compatibility recheck

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G12-SYNC-ERROR-WORKSPACE-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | DNS-G12-001 and preservation of the baseline public C ABI |
| Owner role | compatibility-reviewer/g12-sync-error-rereview-001 |
| Status | BLOCKED for formal G12, DNS-G12-001 resolved |
| Revision | `b310acdedcee93c8545b2180b5713355f6412a7a` plus parser SHA-256 `296460011befc2cf52fe780e9e2e15a6f4ff186b7f1b9c7056ecace2e6ea2147` |
| Source artifacts | [Delegation](../../protocol-orchestrator/native-readiness-001/delegations/compatibility-reviewer-g12-sync-error-rereview-001.md), [gate record](reviews/g12-sync-error-rereview.md) |
| Open questions | G13 request contract resolution and acceptance of observable response-error changes. |
| Limitations | Linux x86-64 local comparison and static branch review. |

Commands ran in `/mnt/development/Codex/Ratatoskr-dns-implementation-20260913`. Writes in the repository were limited to this README, `compatibility-report.md`, `reviews/g12-sync-error-rereview.md` and `completion-report.md`. Isolated build scratch was `/tmp/ratatoskr-g12-sync-rereview.Nc6p2U`. The protocol-orchestrator owns shared state and handoff routing.

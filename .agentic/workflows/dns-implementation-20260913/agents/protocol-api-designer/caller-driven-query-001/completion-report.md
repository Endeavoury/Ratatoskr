# Caller-driven DNS design completion

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-CALLER-DRIVEN-QUERY-COMPLETION-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | Native DNS request API |
| Owner role | protocol-api-designer/caller-driven-query-001 |
| Status | READY_FOR_REVIEW |
| Revision | Local design SHA-256 `745d725174fbc430b5eb5bbb30557e0d6d6f4538103abef55a0ea47f874551de` |
| Source artifacts | Git `b310acdedcee93c8545b2180b5713355f6412a7a` plus parser SHA-256 `296460011befc2cf52fe780e9e2e15a6f4ff186b7f1b9c7056ecace2e6ea2147`. The [design](api-design.md) records the source approvals and compatibility evidence. |
| Assumptions | Current A/IN request profile, caller-owned sockets and existing context serialization contract. |
| Open questions | None within the assigned design. |
| Limitations | Static design review only. Source and runtime verification require later assignments. |

**ROLE.** protocol-api-designer/caller-driven-query-001, Codex `/root/dns_product_design`.

**STATUS.** READY_FOR_REVIEW.

**SUMMARY.** DNS-G13-001 and DNS-G13-002 have an implementable ABI 1 proposal. One borrowed wire view exposes UDP payload or same-query TCP frame. A monotonic clock helper and deadline check cover timer-only expiry, and feed checks reject late input before consumption. All three are discoverable through one additive capability bit.

**ARTIFACTS CREATED.** [Workspace README](README.md), [API design](api-design.md), and this completion report.

**ARTIFACTS MODIFIED.** Only the newly authored workspace artifacts were written.

**DECISIONS MADE.** The initialized zero deadline keeps caller-controlled timing. Finite deadlines expire at equality and span both transports. A start already expired returns timeout with a NULL request. A valid late feed fails terminally with zero TCP consumption. The implementation uses one framed outgoing allocation per request and releases it on terminal transitions. [Design contract](api-design.md)

**OPEN QUESTIONS.** None within this proposal.

**BLOCKERS.** None to independent review.

**HANDOFF REQUIRED.** Return to `protocol-orchestrator/dns-product-001` with the design digest above for review routing. The design includes concrete realization paths and acceptance cases.

**RECOMMENDED NEXT ROLE.** Independent binding-api-designer for G4 lifetime and representability, plus compatibility-reviewer for additive ABI, existing behavior and migration.

**WORKING DIRECTORIES.** Commands ran from `/mnt/development/Codex/Ratatoskr-dns-implementation-20260913`. The three output files are under `.agentic/workflows/dns-implementation-20260913/agents/protocol-api-designer/caller-driven-query-001/`.

**VALIDATION EVIDENCE.** Verified HEAD, pinned parser digest, matching source references, Markdown links, workspace file boundary, and whitespace. Statically traced request start, builder ownership, transport switches, feeds, slot release, and context detach against the pinned source. Build/test execution and independent approvals apply to future review and realization work.

**MODEL / REASONING USED.** Repository policy Sol/medium. Delegation requested Codex `gpt-6.2-sol` with medium reasoning. Effective runtime provider, model and effort are unavailable from worker telemetry.

**USAGE AND ESCALATIONS.** One attempt. No settings changes or escalation. Usage and spend telemetry are unavailable.

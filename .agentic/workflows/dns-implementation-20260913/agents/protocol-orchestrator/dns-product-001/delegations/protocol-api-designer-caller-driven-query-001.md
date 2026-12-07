# Design the missing caller-driven DNS operations

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-CALLER-DRIVEN-QUERY-001 |
| Workflow ID | dns-implementation-20260913 |
| Owner | protocol-orchestrator/dns-product-001 |
| Status | IN_PROGRESS |
| Revision | Git b310acdedcee93c8545b2180b5713355f6412a7a and scoped local compatibility fix |
| Source | Native request handoff, G4/G7/G8 evidence, and revised product scope |

**Role and scope.** Act as `protocol-api-designer`, Codex `/root/dns_product_design`. Close the outgoing-query and deadline design gaps identified in `.agentic/workflows/dns-implementation-20260913/agents/protocol-orchestrator/native-readiness-001/handoffs/native-request-contract.md`. This is a bounded additive ABI 1 design. Leave synchronous behavior, existing layouts, binding contracts, resource limits and DNS policy intact.

**Read first.** `AGENTS.md`, `.hermes/skills/protocol-api-designer/SKILL.md`, and required shared contracts from that skill. Read `docs/{architecture,repository-layout,abi,dns}.md`, workflow state, G3/G4 and compatibility evidence, public DNS header, request implementation/private structure, and shared query builder.

**Direction.** Specify the minimum usable public API. Prefer a borrowed, immutable transport-ready query accessor that returns the UDP datagram in UDP_PENDING and the same query prefixed with its length in TCP_PENDING, using the existing native builder and correlation ID. Include a clock helper for the deadline domain and a polling or time-check operation if needed for timeouts without incoming data. Define zero deadline default, already-expired outcome, check ordering on feed, cleanup/slot release, empty feed behavior, output validity, getter lifetime, and discoverability. Use an actual monotonic platform clock and verify ownership across context/cancellation/destruction. Keep socket I/O with callers in this incremental path. Consider the existing A-only signature and explicitly preserve that profile. Use common success cases for verification and do not create vulnerability reproductions.

**Paths.** Commands from `/mnt/development/Codex/Ratatoskr-dns-implementation-20260913`. Create only `.agentic/workflows/dns-implementation-20260913/agents/protocol-api-designer/caller-driven-query-001/README.md`, `.agentic/workflows/dns-implementation-20260913/agents/protocol-api-designer/caller-driven-query-001/api-design.md`, and `.agentic/workflows/dns-implementation-20260913/agents/protocol-api-designer/caller-driven-query-001/completion-report.md`. All other paths remain read-only. Source and tests are for later assignments. No further delegation or external actions.

**Acceptance.** Return one precise implementable design with prototypes, capability bit if needed, lifetime/error semantics, migration, testable cases, and exact implementation paths. Call out any choices inconsistent with earlier designs and scope the replacement. Existing code remains compatible. Stop on a substantive unresolved design choice. Policy Sol/medium, dispatch Codex `gpt-6.2-sol` / `medium`. Runtime telemetry if available, no hard budget.

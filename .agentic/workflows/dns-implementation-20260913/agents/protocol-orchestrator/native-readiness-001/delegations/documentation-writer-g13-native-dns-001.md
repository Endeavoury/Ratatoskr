# Native DNS documentation assignment

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | dns-g13-native-dns-001-delegation |
| Workflow ID | dns-implementation-20260913 |
| Target | Ratatoskr native DNS client |
| Owner | protocol-orchestrator/native-readiness-001 |
| Status | IN_PROGRESS |
| Revision | Git b310acdedcee93c8545b2180b5713355f6412a7a |
| Source artifacts | Approved native design, G7/G8 evidence and maintained headers and code cited below |
| Open questions | Route any discrepancy that affects public guidance to the orchestrator |
| Limitations | Existing G9 evidence is deferred per [decision](../decisions/g9-deferral.md). |

**Role and goal.** `documentation-writer` updates native DNS user guidance to accurately describe the current C ABI and checked behavior. Cover the existing synchronous path, the externally driven request lifecycle, failure and cancellation, result/endpoint/context ownership, resource defaults and setting limits, and migration and feature boundaries where applicable. Keep existing surrounding material and use concise examples only when implementable from public entry points.

**Working directories.** Commands from `/mnt/development/Codex/Ratatoskr-dns-implementation-20260913`. Work in `.agentic/workflows/dns-implementation-20260913/agents/documentation-writer/g13-native-dns-001/`, owned by Codex `/root/dns_documentation`. This assignment is the sole writer of the two assigned documentation files. Run one bounded pass and report missing or contradictory evidence instead of guessing. No further delegation.

**Read first.** `AGENTS.md`, `.hermes/skills/documentation-writer/SKILL.md`, `docs/{architecture,repository-layout,abi,contributing}.md`, and `docs/agentic/{ARCHITECTURE,ARTIFACTS,HANDOFFS,DIRECTORIES,REVIEW_GATES,MODEL_POLICY}.md`. Read the workflow state and the G9 deferral decision. Follow the records for approved G4, G7 and G8 to their underlying API design and review evidence. Use the exact native baseline and inspect `include/ratatoskr/dns.h`, `src/protocols/dns/dns_client.c`, supported constants in `dns_internal.h`, and relevant existing DNS tests. The local sanitizer CTest result is summarized in the orchestrator workspace README. Use source and executed evidence for public claims.

**Write allowlist.** `docs/dns.md`, `docs/abi.md`, and only `README.md`, `documentation-report.md`, and `completion-report.md` within the assignment workspace. Every other path is read-only. Report the two documentation file digests, behavior-to-evidence trace, checks, unresolved questions and limitations. G9 is deferred and open. Keep workflow scheduling details in your report and public behavior in the user docs.

**Acceptance and handoff.** Verify documented usage, public ownership, errors, option behavior, limits, and exact capability claims against approved native evidence. Check local links and the write boundary. Return a revision-pinned `READY_FOR_REVIEW` candidate to the orchestrator for independent G13 review, or identify specific blockers. Source, ABI, vectors, tests, G9 and shared state are outside this assignment.

**Model and reasoning.** Repository default requests Luna/low for bounded technical documentation. Dispatch uses OpenAI Codex `gpt-5.6-luna` with `low`. Record observed settings and usage when exposed. No hard budget was supplied.

# Independent directory ownership review assignment

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | agent-directory-ownership-directory-review-assignment |
| Workflow ID | agent-directory-ownership |
| Target | Ratatoskr agent framework |
| Owner role | protocol-orchestrator (`/root`) |
| Status | READY_FOR_REVIEW |
| Revision | Candidate `42b0611efa90e4b62f06d07cca64044ae9f090a7` |
| Source artifacts | Candidate tree and author handoff at the candidate commit |
| Assumptions | Scoped framework review under the original maintenance entry |
| Open questions | Independent review disposition |
| Limitations | Repository evidence only. Hermes runtime behavior was outside the original change. |

**Role and goal.** `final-reviewer` provides independent scoped acceptance of the directory ownership refactor. The user authorized resuming current work sequentially. The committed author handoff supplies the original framework-only scope. The previous reviewer startup hit a usage limit. This assignment resumes the same review with a fresh agent that did not author the candidate.

**Model and reasoning.** The handoff requests OpenAI `gpt-5.6-sol` at `medium`. Codex offers the current `gpt-6.2-sol` Sol tier at `medium`, selected as the equivalent for this assignment. Record the observed dispatch and any verified runtime details or usage in the completion report. Exact provider-side telemetry is unknown unless exposed. Read the required contracts in full, aim for a 200–400 word completion summary, and retry once for a correctable execution failure. No hard cap was supplied. Route technical findings to their owner before re-review. Stop on repeated failure, unavailable mandatory evidence, a scope conflict, or a recorded disposition.

**Working directories.** Run commands from `/mnt/development/Codex/Ratatoskr`. The artifact workspace is `.agentic/workflows/agent-directory-ownership/agents/final-reviewer/directory-review/`, owned by `final-reviewer`, assignment `directory-review`, Codex agent `/root/directory_review`. Shared source write paths are empty. The orchestrator owns this packet and any subsequent handoff closure. The original author artifacts stay in their recorded workspace.

**Read first.** Read `AGENTS.md`, `.hermes/skills/final-reviewer/SKILL.md`, `docs/architecture.md`, `docs/repository-layout.md`, `docs/abi.md`, and `docs/agentic/{README,DIRECTORIES,WORKFLOW,ROLES,ARTIFACTS,HANDOFFS,REVIEW_GATES,MODEL_POLICY}.md`. Use `.agentic/templates/{gate-review,completion-report}.md` for the output format. The existing maintenance entry and handoff define the scope. Protocol lifecycle gates and a protocol manifest or state file are outside this scoped review.

**Inputs.** Compare Git baseline `378b452de858c4dc349f07ac2c7765d216a92fe0` with candidate `42b0611efa90e4b62f06d07cca64044ae9f090a7`. Read the entry, handoff, documentation report, completion report, validation log and digest manifest under `.agentic/workflows/agent-directory-ownership/agents/documentation-writer/directory-refactor/` at the candidate commit. The candidate manifest SHA-256 is `02111bc86f16dc6c2e96e384e83c5ad8559c2120e3d0ec9532e806a5eea9477a`. Review the submitted candidate at `READY_FOR_REVIEW`.

**Write allowlist.** Within the review workspace, create `README.md` for the instantiated workspace, `scoped-review.md` for the gate record and `completion-report.md` for disposition and handoff. Every other path is read-only. Report any needed fixes to the orchestrator for routing to the documentation writer. Further delegation is outside this assignment.

**Acceptance.** Independently verify all reviewed digests and changed paths, 16-role coverage, valid local links, coherent ownership and shared-file coordination, resumption and reviewer independence, and adherence to framework-only scope. Record the exact reviewed inputs, independent identity, checks, limitations, and disposition. Give the orchestrator the review path and any concrete findings with their owner, required action and re-review criteria. The orchestrator owns closure after accepting the review record.

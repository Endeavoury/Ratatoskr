# Independent native DNS documentation review assignment

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G13-NATIVE-DOC-REVIEW-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | Ratatoskr native DNS client |
| Owner | protocol-orchestrator/native-readiness-001 |
| Status | IN_PROGRESS |
| Revision | Native Git b310acdedcee93c8545b2180b5713355f6412a7a and documentation digests below |
| Open questions | Independent G13 disposition |
| Limitations | Maintainer deferred G9. Review covers native docs. |

**Role and scope.** Act as independent `conformance-reviewer` for G13. Check the submitted native DNS and ABI docs against the approved design, public C headers, implementation and approved native verification. The author's role is `documentation-writer/g13-native-dns-001`, Codex `/root/dns_documentation`. Your reviewer identity is `/root/dns_doc_review` and your assignment is `g13-native-doc-review-001`. Review documentation correctness, claims and limits before compatibility work. G11 and G9 are outside the review scope. Review findings go to the orchestrator.

**Working directories.** Run commands in `/mnt/development/Codex/Ratatoskr-dns-implementation-20260913`. Write only `.agentic/workflows/dns-implementation-20260913/agents/conformance-reviewer/g13-native-doc-review-001/README.md`, `.agentic/workflows/dns-implementation-20260913/agents/conformance-reviewer/g13-native-doc-review-001/reviews/g13-native-dns.md`, and `.agentic/workflows/dns-implementation-20260913/agents/conformance-reviewer/g13-native-doc-review-001/completion-report.md`. These files hold the scope, G13 gate disposition and completion. All other paths, including docs and workflow state, are read-only. No shared source writer or further delegation.

**Required reading.** `AGENTS.md`, `.hermes/skills/conformance-reviewer/SKILL.md`, `docs/{architecture,repository-layout,abi}.md`, and `docs/agentic/{ARTIFACTS,BINDING_LIFECYCLE,DIRECTORIES,HANDOFFS,MODEL_POLICY,REVIEW_GATES}.md`. Read the workflow state, [maintainer decision](../decisions/g9-deferral.md), the documentation report and completion in `.agentic/workflows/dns-implementation-20260913/agents/documentation-writer/g13-native-dns-001/`, and the approved G4, G7, and G8 artifacts tracked in state. Verify candidate public behavior against the pinned source and headers. The five-test deterministic sanitizer run is supplemental evidence in the orchestration README.

**Review inputs.** `docs/dns.md` SHA-256 `e2f825a2f8fdea225a0564f477809a3a591a1812c15e89d368ecff7d73a551b8`. `docs/abi.md` SHA-256 `fa946c1f108fdac4be1ce6c0e89dfe42c7537a7be142d7a12305ddf29c5f0dac`. Validate these exact digests before judging. Use `.agentic/templates/gate-review.md` and `.agentic/templates/completion-report.md` for durable outputs.

**Acceptance.** Independently verify entry points, error and cancellation semantics, ownership/lifetimes, actual resource limits, capability and support claims, compatibility wording, local links, and documentation-only boundaries. Record approval or concrete changes required tied to exact source and document revisions. Do not invent missing behavior or rerun fuzzing. Report any conflict to the orchestrator. Stop after the scoped disposition or a concrete blocker. One bounded review pass and a correction recheck if needed.

**Model and reasoning.** Policy requests OpenAI Terra/medium. Codex dispatch requests `gpt-6.1-terra` / `medium` as the available equivalent. Record runtime settings or usage if exposed. No hard budget supplied.

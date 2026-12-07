# Correct the native DNS documentation after G13 review

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G13-NATIVE-DNS-CORRECTION-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | Ratatoskr native DNS at Git b310acdedcee93c8545b2180b5713355f6412a7a |
| Owner | protocol-orchestrator/native-readiness-001 |
| Status | IN_PROGRESS |
| Source artifacts | Independent review at .agentic/workflows/dns-implementation-20260913/agents/conformance-reviewer/g13-native-doc-review-001/reviews/g13-native-dns.md and initial documentation report at .agentic/workflows/dns-implementation-20260913/agents/documentation-writer/g13-native-dns-001/documentation-report.md |
| Open questions | API gaps are tracked separately for design and compatibility |
| Limitations | Documentation only. G9 is deferred. |

`documentation-writer`, Codex `/root/dns_documentation`, owns this correction. Run from `/mnt/development/Codex/Ratatoskr-dns-implementation-20260913`. Apply the entry checks, evidence reading, and related scope from the [original author packet](documentation-writer-g13-native-dns-001.md). Read the exact G13 findings and approved design references before changing the docs. The current native source and API are the same baseline as the first pass.

Address DNS-G13-001 and DNS-G13-002 in the user docs. Lead with the synchronous C API as the supported end-to-end entry point, and describe the exposed state-machine primitives at their actual usable boundary. The request keeps the outgoing DNS message and correlation ID private. The deadline field is presently unused, and callers cannot rely on its enforcement. Distinguish cancellation of the event-driven state object from synchronous in-flight cancellation. Correct any directly related overclaims on limits and capabilities indicated in the review. Technical findings stay open for the compatibility assessment and a design/implementation owner. Documenting observed limitations grants no acceptance of the underlying G4 discrepancy.

Write only `docs/dns.md`, `docs/abi.md`, `.agentic/workflows/dns-implementation-20260913/agents/documentation-writer/g13-native-dns-correction-001/README.md`, `.agentic/workflows/dns-implementation-20260913/agents/documentation-writer/g13-native-dns-correction-001/documentation-report.md`, and `.agentic/workflows/dns-implementation-20260913/agents/documentation-writer/g13-native-dns-correction-001/completion-report.md`. The initial author and review artifacts, source, tests, and shared state are read-only. Report corrected SHA-256 digests, the resolution of each documentation finding and any residual technical issue. Return `READY_FOR_REVIEW` to the orchestrator for independent re-review. Stop after one correction pass or an evidence conflict. No further delegation or external actions.

The existing Codex Luna/low author session is reused for this bounded correction. Record actual metadata and usage when exposed. No hard budget supplied.

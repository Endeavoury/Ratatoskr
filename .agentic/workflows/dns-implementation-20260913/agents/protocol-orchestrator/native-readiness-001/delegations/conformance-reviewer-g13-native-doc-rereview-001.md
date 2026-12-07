# Re-review the revised native DNS documentation

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G13-NATIVE-DOC-REREVIEW-001 |
| Workflow ID | dns-implementation-20260913 |
| Owner | protocol-orchestrator/native-readiness-001 |
| Revision | Native Git b310acdedcee93c8545b2180b5713355f6412a7a, revised docs pinned below |
| Status | IN_PROGRESS |
| Open questions | Independent review of revised guidance |
| Limitations | Native documentation evidence only |

Use the [original G13 review packet](conformance-reviewer-g13-native-doc-review-001.md) for role, working directory, read-first contract, baseline, review criteria and stopping conditions. This is the one authorized correction recheck. The reviewer is Codex `/root/dns_doc_review`, independent of the original author and correcting author `/root/dns_documentation`. Continue on Codex Terra/medium as dispatched previously.

Read the initial gate review at `.agentic/workflows/dns-implementation-20260913/agents/conformance-reviewer/g13-native-doc-review-001/reviews/g13-native-dns.md`, the correction report at `.agentic/workflows/dns-implementation-20260913/agents/documentation-writer/g13-native-dns-correction-001/documentation-report.md`, and the [open technical handoff](../handoffs/native-request-contract.md). Validate the revised candidate `docs/dns.md` SHA-256 `3f39fd3100f96940cd8e3db86872a1bbe71621242becc591a9f30fc78e7e61f5` and `docs/abi.md` SHA-256 `01d03ed042b3abe0df81d781246aeee9c50746ad4fc22d2d46a85187aca07188`.

Record whether the revised native docs meet the applicable G13 evidence and accuracy criteria for the actual implemented behavior. Distinguish documentation corrections from the open native contract discrepancies and deferred G9. Do not waive unresolved technical findings or accept them for release. If a G13 approval is blocked on technical owner disposition, state the condition and which remaining evidence has independently passed.

Write only `.agentic/workflows/dns-implementation-20260913/agents/conformance-reviewer/g13-native-doc-rereview-001/README.md`, `.agentic/workflows/dns-implementation-20260913/agents/conformance-reviewer/g13-native-doc-rereview-001/reviews/g13-native-dns-rereview.md`, and `.agentic/workflows/dns-implementation-20260913/agents/conformance-reviewer/g13-native-doc-rereview-001/completion-report.md`. Everything else is read-only. Report the exact disposition to the orchestrator and stop. No external actions, fuzzing, source edits, or further delegation.

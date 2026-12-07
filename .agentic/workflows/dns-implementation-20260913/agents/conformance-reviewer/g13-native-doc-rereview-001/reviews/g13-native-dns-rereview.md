# G13 native DNS documentation correction re-review

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G13-NATIVE-DOC-REREVIEW-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | Native DNS documentation and ABI guidance |
| Owner role | conformance-reviewer/g13-native-doc-rereview-001 |
| Status | CHANGES_REQUESTED |
| Revision | Native Git b310acdedcee93c8545b2180b5713355f6412a7a; docs/dns.md SHA-256 3f39fd3100f96940cd8e3db86872a1bbe71621242becc591a9f30fc78e7e61f5; docs/abi.md SHA-256 01d03ed042b3abe0df81d781246aeee9c50746ad4fc22d2d46a85187aca07188 |
| Source artifacts | Original review `conformance-reviewer/g13-native-doc-review-001/reviews/g13-native-dns.md`; correction `documentation-writer/g13-native-dns-correction-001/documentation-report.md`; `protocol-orchestrator/native-readiness-001/handoffs/native-request-contract.md`; original assignment and its pinned G4/G7/G8 evidence |
| Assumptions | Scoped native documentation recheck, no binding conformance judgment. |
| Open questions | Technical owner disposition for DNS-G13-001 and DNS-G13-002; fallback sentence correction. |
| Limitations | Static review only; no new tests, fuzzing, Windows execution, external traffic or compatibility assessment. G9 remains deferred and applicable. |

## Gate identity

G13 applicable. Candidate author and correction author: `documentation-writer`, `/root/dns_documentation`. Independent re-reviewer: `conformance-reviewer/g13-native-doc-rereview-001`, `/root/dns_doc_review`; reviewer did not author candidate docs or implementation. Date 2026-12-07. Requested Codex `gpt-6.1-terra` / medium; actual provider/model/effort and usage not exposed, unknown.

## Evidence and checks

| Criterion | Evidence and result | Limitation |
| --- | --- | --- |
| Exact revision | `sha256sum` matched both assigned digests; `git rev-parse HEAD` matched b310acdedcee93c8545b2180b5713355f6412a7a. `git diff --check -- docs/dns.md docs/abi.md` passed. | Worktree docs are candidate revisions, not committed. |
| Query and correlation claim | `docs/dns.md:14-18,27-31` and `docs/abi.md` now disclose missing outbound bytes and private ID, and do not claim a usable complete request path. `dns_client.c:267-279,298-303` and public `dns.h` support this description. | Underlying G4 conflict remains open, not accepted or fixed. |
| Deadline | `docs/dns.md:33-35` and `docs/abi.md` disclose the unused deadline and caller-reported failure. `rg deadline_monotonic_ns src include/ratatoskr` finds only the public declaration; `dns_client.c:314` maps externally reported timeout. | Underlying G4 deadline contract remains open. |
| Fallback | `docs/dns.md:18-19` still states accepted correlated TC emits NEED_TCP_FALLBACK without qualification. `dns_client.c:285-294` requires successful parse and TCP slot acquisition; slot refusal instead emits TERMINAL_ERROR / RESOURCE_LIMIT and returns OUT_OF_MEMORY. | Documentation correction required below. |
| Other reviewed criteria | Original review's independent checks of ownership, cancellation, limits, compatibility wording, and links remain applicable to unchanged material; G7/G8 evidence limitations and G9 deferral remain as recorded. | Full G12 and technical release acceptance are separate. |

## Disposition

**CHANGES_REQUESTED.** The revision corrects the main user-facing claims about missing query/correlation and deadline enforcement, but `docs/dns.md:18-19` still promises fallback for accepted correlated TC without the connection admission condition specified in the original review. Documentation-writer should state that a successfully parsed matching TC response triggers fallback only if a TCP connection slot is acquired; otherwise it is a terminal resource-limit error. Recheck the exact revised text against `dns_client.c:282-294`.

The original G13 review also required responsible API/implementation owners to disposition DNS-G13-001 and DNS-G13-002 before approval. The `native-request-contract.md` handoff is explicitly NEEDS_UPSTREAM_CHANGE; it records routing, not that technical disposition. Thus G13 approval additionally remains blocked on revision-bound owner disposition and any applicable renewed evidence, even where current documentation accurately describes present behavior. Do not waive these technical findings or accept them for release. Return to the orchestrator for routing; only the orchestrator advances workflow state. G9 is still deferred, not passed.

# Gate review: independent native DNS documentation

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G13-NATIVE-DOC-REVIEW-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | Native DNS documentation and ABI guidance |
| Owner role | conformance-reviewer/g13-native-doc-review-001 |
| Status | CHANGES_REQUESTED |
| Revision | Native Git b310acdedcee93c8545b2180b5713355f6412a7a; docs/dns.md SHA-256 e2f825a2f8fdea225a0564f477809a3a591a1812c15e89d368ecff7d73a551b8; docs/abi.md SHA-256 fa946c1f108fdac4be1ce6c0e89dfe42c7537a7be142d7a12305ddf29c5f0dac |
| Source artifacts | documentation-writer/g13-native-dns-001/documentation-report.md and completion-report.md; native-readiness-001/decisions/g9-deferral.md; public headers and native source at Git revision above; approved G4, G7, G8 records below |
| Assumptions | Review of native surface only; no binding conformance judgment. |
| Open questions | Blocking: owner disposition of request send/correlation and deadline discrepancies. |
| Limitations | Static independent review and existing evidence; no test, fuzz, external traffic, Windows execution, or compatibility assessment performed. G9 remains deferred and applicable. |

## Gate identity

- G13 applicable, native documentation stage. Author `documentation-writer/g13-native-dns-001`, agent `/root/dns_documentation`; reviewer `conformance-reviewer/g13-native-doc-review-001`, agent `/root/dns_doc_review`. Reviewer did not author candidate docs or implementation.
- Date: 2026-12-07. Requested Codex `gpt-6.1-terra` / medium as policy equivalent; actual provider, model, effort and usage unavailable to this reviewer, therefore unknown.
- Supporting evidence: G4 `protocol-api-designer/g4-compatibility-remediation-001/api-design.md` and `g4-api-design-001/api-design.md`, G4 accounting binding-lifetime review `binding-api-designer/g8-accounting-lifetime-review-001/reviews/g4-g8-accounting-binding-lifetime-review.md`, and accounting compatibility review `compatibility-reviewer/g8-accounting-compatibility-review-002/reviews/g12-g4-g8-accounting-compatibility-review.md`; G7 `protocol-test-engineer/g7-configured-limits-rereview-003/reviews/g7-configured-limits-rereview.md` and G8 `security-reviewer/g8-configured-limits-security-rereview-001/reviews/g8-configured-limits-security-rereview.md` approve native candidate 1a371fe8083e72304740d983dcb7f9f6033b6b7f with stated limitations. Current native source is pinned by b310acdedcee93c8545b2180b5713355f6412a7a. Orchestrator README records five passing sanitizer CTest checks as supplemental evidence, not this reviewer's run.

## Evidence and checks

| Criterion | Evidence and result | Limitation |
| --- | --- | --- |
| Exact candidate and boundary | `sha256sum` matched both assigned digests; `git rev-parse HEAD` matched b310acde. Candidate docs diff is documentation-only; no tracked native source, public headers, tests, fuzz or root build changes against HEAD. | Existing unrelated workflow changes preserved. |
| Entry points and capability | `docs/dns.md:14-27`; `include/ratatoskr/dns.h:61-87`; `src/protocols/dns/dns_client.c:267-303`: blocking finding DNS-G13-001 below. | Source inspection, no execution. |
| Deadline | `include/ratatoskr/dns.h:61`; `dns_client.c:267-279`; G4 compatibility remediation design § request options: DNS-G13-002 below. | Design/implementation discrepancy requires owner disposition. |
| Ownership and cancellation | `docs/abi.md` ownership/errors; `dns_client.c:240-260,314-317` and accounting design/lifetime review: endpoint copied, pending handles cancelled/detached, COMPLETE result may be taken and terminal handles destroyed; timeout and network failure mapped as stated. | Same-context mutation requires serialization; no concurrency test run. |
| Defaults and limits | `dns_client.c:14-18,63-83,262-265` and `dns_internal.h:9-20` support documented defaults, per-field zero fallback and listed hard checks. G7/G8 cover resource failures on scoped paths. | Name/typed-field and concurrency defaults are not all hard maxima; documentation does not enumerate maxima. Windows runtime not independently verified. |
| Error and protocol behavior | `dns_client.c:282-315` supports event, fallback, incremental TCP, cancellation and terminal no-result descriptions, subject to correlation caveat. | TC fallback needs a successfully parsed matching response and available connection slot; wording should avoid promising fallback for every truncated input. |
| Compatibility and links | `docs/abi.md` describes existing ABI policy; full G12 is separate. Candidate documents contain no local Markdown links; `git diff --check -- docs/dns.md docs/abi.md` passed. | No full compatibility approval claimed. |

## Findings and disposition

**CHANGES_REQUESTED.** Return to orchestrator for routing, with documentation-writer and relevant native API/design owners. This is not a request to change source under this assignment.

1. **DNS-G13-001 — request API described as issuing a usable query without the needed send/correlation interface.** `docs/dns.md:14-27` instructs applications to start, receive matching datagrams, and says the request API issues an A query and supports UDP/TCP fallback. Yet `ratos_dns_request_start` at `dns_client.c:267-279` creates a private random ID and a pending handle; it does not build/send a query. `receive_udp` at lines 298-303 ignores mismatched IDs, and the complete request API in `include/ratatoskr/dns.h` exposes neither outbound query bytes nor the pending request ID. A normal public-ABI caller cannot send a correlated query or reliably supply a matching response. G4 `g4-api-design-001/api-design.md:43,92` describes start emitting a UDP datagram. The capability bitmask claims are not evidence that the full transaction is usable. **Required:** have the responsible API/implementation owners resolve the design/implementation discrepancy and document the verified usable surface and limitations; do not imply a functioning end-to-end externally driven query on this revision. Revise fallback language to distinguish an accepted parsed TC response and connection admission from any truncated input. Re-review exact revised docs against the disposition and any new native evidence.

2. **DNS-G13-002 — deadline contract omitted amid conflicting design and implementation.** `ratos_dns_request_options.deadline_monotonic_ns` is public (`dns.h:61`). G4 `g4-compatibility-remediation-001/api-design.md:46-48` specifies an absolute deadline and rejection when already expired, while `request_start` never reads or stores that field and no request code uses it. Documentation does not disclose that timeout must be driven externally via `ratos_dns_request_transport_failed`, leaving the API limitation and approved design conflict hidden. **Required:** route to the responsible API/implementation owner for disposition; document the behavior actually established after resolution, including who enforces deadlines, and do not claim automatic enforcement without evidence. Re-review with exact candidate revisions.

G9 is deferred rather than passed; this disposition does not advance workflow state or authorize G12, source changes, or final acceptance.

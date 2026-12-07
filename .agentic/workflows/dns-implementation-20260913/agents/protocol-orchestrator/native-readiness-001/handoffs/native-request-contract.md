# Native DNS request contract follow-up

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-NATIVE-REQUEST-CONTRACT-001 |
| Workflow ID | dns-implementation-20260913 |
| Stage | G13 finding returned to G4 contract owner |
| Target | Native DNS request API at Git b310acdedcee93c8545b2180b5713355f6412a7a |
| Owner | protocol-orchestrator/native-readiness-001 |
| Destination | protocol-api-designer and maintainer |
| Status | COMPLETE for DNS-G13-001 and DNS-G13-002 |
| Source | .agentic/workflows/dns-implementation-20260913/agents/conformance-reviewer/g13-native-doc-review-001/reviews/g13-native-dns.md |
| Limitation | Documentation correction scope |

The G13 reviewer found two gaps between the approved G4 contract and the native request implementation. DNS-G13-001 concerns sending and correlating a query via the public request interface. DNS-G13-002 concerns enforcement of the public absolute deadline field. The documentation writer corrected the user guidance to reflect the available capabilities. The compatibility reviewer should assess both gaps against the original public ABI and approved design, and record the impact on any release claim.

A future design owner must disposition both findings. Verify the approved capability contract and the public path to send a request and correlate a reply. Determine the deadline semantics that callers can rely on, and identify any exact changes and independent review requirements. Acceptance requires a revision-bound technical disposition, accurate public guidance, and applicable renewed approvals. The current assignment authorizes documentation and compatibility review.

The G12 recheck resolved DNS-G12-001 after the private parser correction. It separately calls for a maintainer decision on release treatment of synchronous resource admission, record-limit and OPT error outcomes, and corresponding CLI exit behavior. The final ABI and documentation evidence should reflect that decision. [Compatibility recheck](../../../compatibility-reviewer/g12-sync-error-rereview-001/compatibility-report.md)

## Resolution and closure

The approved additive caller-driven API exposes the UDP query and framed TCP fallback query and enforces a finite monotonic deadline. The revised public documentation passed independent review. This closes both original request contract findings. Remaining release treatment has its own handoff. [Product evidence](../../dns-product-001/completion-report.md) · [Release behavior](../../dns-product-001/handoffs/release-compatibility.md)

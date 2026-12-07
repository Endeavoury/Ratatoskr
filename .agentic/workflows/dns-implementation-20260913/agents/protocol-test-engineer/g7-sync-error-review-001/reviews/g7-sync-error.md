# G7 review: DNS synchronous error correction

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G7-SYNC-ERROR-REVIEW-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | DNS private question-validation correction |
| Owner role | protocol-test-engineer/g7-sync-error-review-001 |
| Status | APPROVED |
| Revision | Git b310acdedcee93c8545b2180b5713355f6412a7a plus parser SHA-256 296460011befc2cf52fe780e9e2e15a6f4ff186b7f1b9c7056ecace2e6ea2147 |
| Source artifacts | Delegation, implementation report, G12 finding, approved G4/G5 and historical G7/G8 evidence, and test report referenced in ../test-report.md |
| Assumptions | Existing sanitizer build reflects the pinned source; Ninja found it current. |
| Open questions | None for this bounded G7 review. |
| Limitations | No dedicated dynamic exercise of affected branches; G8 and G9 remain separate. |

## Gate identity

G7 is applicable to the bounded `native_verification` of DNS-G12-001. The correction author is `c-protocol-implementer/g12-sync-error-remediation-001`, Codex `/root/dns_sync_fix`. Reviewer `protocol-test-engineer/g7-sync-error-review-001`, Codex `/root/dns_sync_g7`, did not author the source or its implementation report. Review date 2026-12-07. Requested Codex `gpt-6.1-terra` / medium; actual model, effort and usage are not exposed to this reviewer.

## Evidence and checks

| Criterion | Evidence | Result / limitation |
| --- | --- | --- |
| Pinned correction and scope | `../test-report.md`, parser diff and digest | Exactly the assigned one-line parser delta; digest matches. |
| Failure and ownership semantics | Baseline `42b0611efa90e4b62f06d07cca64044ae9f090a7`, candidate parser and synchronous client | Both affected exits return protocol error and NULL; name-decode errors preserved; normal path overwrites temporary error before publication. Static inspection only. |
| Design and existing evidence | G4/G5 closures, analysis DNS-REQ-013/022/023, historical G7/G8 records as indexed in test report | Consistent with bounded correction; earlier reviews do not approve this changed source. |
| Existing checks | `../test-report.md` | Sanitizer build succeeds; 5/5 registered CTest checks pass; no dedicated branch coverage claimed. |

## Disposition

APPROVED for this exact bounded correction. No new blocking finding identified. Orchestrator should record this disposition and route independent G8 as assigned. This is not a full native acceptance, a G8/G9 verdict, or a closure of the wider G12 findings.

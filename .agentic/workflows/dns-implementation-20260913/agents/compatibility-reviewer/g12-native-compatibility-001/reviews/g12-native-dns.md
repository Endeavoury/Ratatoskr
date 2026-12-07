# G12 independent native DNS compatibility assessment

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G12-NATIVE-GATE-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | Native C ABI and DNS behavior |
| Owner role | compatibility-reviewer/g12-native-compatibility-001 |
| Status | CHANGES_REQUESTED |
| Revision | Candidate `b310acdedcee93c8545b2180b5713355f6412a7a`, baseline `42b0611efa90e4b62f06d07cca64044ae9f090a7` |
| Source artifacts | [Compatibility report](../compatibility-report.md), [G13 re-review](../../../conformance-reviewer/g13-native-doc-rereview-001/reviews/g13-native-dns-rereview.md), [G7 review](../../../protocol-test-engineer/g7-configured-limits-rereview-003/reviews/g7-configured-limits-rereview.md), [G8 review](../../../security-reviewer/g8-configured-limits-security-rereview-001/reviews/g8-configured-limits-security-rereview.md) |
| Assumptions | The supported ABI surface is declared in `include/ratatoskr/`. |
| Open questions | Request capability and deadline contract disposition, and release treatment of synchronous limits and error changes. |
| Limitations | Linux x86-64 local comparison. Binding and package execution outside scope. G9 evidence deferred. |

## Gate identity

- Applicable gate G12, `compatibility` stage. Assessment performed under the maintainer’s sequential scheduling decision. G13 remains a prerequisite to formal approval.
- Reviewed source author role `c-protocol-implementer`, G4 design author role `protocol-api-designer`, and documentation author `documentation-writer`, agent `/root/dns_documentation`. Reviewer Codex `/root/dns_compatibility` authored none of those inputs and no delegated work.
- Assessment date 2026-12-07. Requested Codex `gpt-6.2-sol` / `medium` as the Sol policy equivalent. Effective provider/model/effort and token/spend telemetry are not exposed to the reviewer.

## Evidence and checks

| Criterion | Inputs | Assessment |
| --- | --- | --- |
| Exact revision and earlier evidence | Both Git revisions above, G4 design correction `e3c63fdb0766afc86d28fc32ec3071d1e7ec762c`, G4 private accounting design `4a37fc293c842b206190bad369e2a3e1ad00008c`, G7/G8 candidate `1a371fe8083e72304740d983dcb7f9f6033b6b7f` | Candidate HEAD matched. Reviewed G7/G8 native source and headers match the current build inputs. The prior reviews cover their recorded scopes. |
| Public binary/source comparison | Exact-revision `git archive` builds with GCC 16.2.1, header comparison, C++11 syntax, ELF `nm -D`/`readelf`, C11 layout probe | All 37 baseline public signatures and all 45 baseline ELF symbol names/types retained. Candidate adds 16 public functions and three private exports. Old and new public query-options layout is identical. Both libraries have SONAME `libratatoskr.so.1`, ABI 1, product 0.1.0. Two pre-existing private transport exports have changed signatures. |
| Synchronous behavior | Existing `ratos_abi_tests`, `ratos_cli_help`, `ratos_dns_udp_tcp_integration`, and baseline CLI with candidate shared library | All targeted checks passed. Static comparison found blocking DNS-G12-001 in malformed/mismatched echoed-question rejection and synchronous success/result ownership. Resource admission and unsupported OPT also change observable rejection behavior. No dedicated reproduction was performed. |
| Request API and migration | `include/ratatoskr/dns.h`, `dns_client.c`, G4 design and `DNS-NATIVE-REQUEST-CONTRACT-001` | Additive declarations do not require a new ABI major by themselves. DNS-G13-001 and DNS-G13-002 prevent approval of the new capability and deadline contract. Existing bindings remain outside scope. |
| Approved documentation | `docs/dns.md` SHA-256 `f85107b6a1cb9c3687896d598e915cd466b5b252445c2cc51899183cf5edd761`; `docs/abi.md` SHA-256 `01d03ed042b3abe0df81d781246aeee9c50746ad4fc22d2d46a85187aca07188` | Digests match the delegation. The G13 re-review’s DNS input digest predates the TCP-slot wording correction. G13 remains CHANGES_REQUESTED pending the request contract owner disposition and independent approval of the exact resulting revisions. |

## Disposition

**CHANGES_REQUESTED.** The protocol-orchestrator should route DNS-G12-001 to `c-protocol-implementer` for restoration of the stable synchronous rejection and success/result contract, with revision-bound independent verification and affected gate review. The pending `DNS-NATIVE-REQUEST-CONTRACT-001` routes DNS-G13-001 and DNS-G13-002 to the protocol-api-designer and maintainer. Obtain an accepted treatment of the remaining synchronous error changes, and independent G13 approval on the exact native/documentation revisions before re-reviewing G12. Maintain G9 as blocked and applicable and G14 as blocked under the recorded deferral.

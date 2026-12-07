# G12 recheck of the DNS synchronous error correction

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G12-SYNC-ERROR-GATE-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | DNS-G12-001 and retained Linux public ABI |
| Owner role | compatibility-reviewer/g12-sync-error-rereview-001 |
| Status | BLOCKED for formal G12, DNS-G12-001 resolved |
| Revision | Candidate `b310acdedcee93c8545b2180b5713355f6412a7a` plus parser SHA-256 `296460011befc2cf52fe780e9e2e15a6f4ff186b7f1b9c7056ecace2e6ea2147`; baseline `42b0611efa90e4b62f06d07cca64044ae9f090a7` |
| Source artifacts | [Compatibility recheck](../compatibility-report.md), exact pins below |
| Assumptions | The supported ABI surface is declared in `include/ratatoskr/`. |
| Open questions | G13 and the observable synchronous resource and unsupported-extension release treatment. |
| Limitations | Local Linux x86-64. No dedicated reproduction, fuzzing, binding, or package run. |

## Gate identity

G12 applies to native compatibility. Source author `c-protocol-implementer/g12-sync-error-remediation-001` is Codex `/root/dns_sync_fix`. Reviewer `compatibility-reviewer/g12-sync-error-rereview-001` is Codex `/root/dns_compatibility`, independent of the correction, and the author of the initial G12 finding. Review date 2026-12-07. Requested Codex `gpt-6.2-sol` / `medium`, effective settings and usage unknown.

## Evidence and checks

| Input | SHA-256 | Result |
| --- | --- | --- |
| [Initial G12 gate](../../g12-native-compatibility-001/reviews/g12-native-dns.md) | `b2e4a541ed9bfc79743c2a82932a50d39d678780c4d031f2cb826fef5eb61b1b` | Established DNS-G12-001 and the ABI comparison. |
| [Implementation report](../../../c-protocol-implementer/g12-sync-error-remediation-001/implementation-report.md) | `f25e1a1625c8ee5f78f5450b290957f99eb7f9f610fe69e475cebbcdc4339a9c` | Describes the pinned one-line correction. |
| [G7 corrective review](../../../protocol-test-engineer/g7-sync-error-review-001/reviews/g7-sync-error.md) | `c132833c960c1f6df17fa39b5c97b3719ddee85c1ff91053a5e83453057ea288` | APPROVED at the exact parser pin. Five existing CTest checks passed under the sanitizer build. |
| [G8 corrective review](../../../security-reviewer/g8-sync-error-review-001/reviews/g8-sync-error.md) | `354f7551af43062a209f650424aa0881d9a24631b14270b846198bf06f8203f9` | APPROVED at the exact parser pin. Static review confirmed error propagation and no-result ownership. |
| `docs/dns.md` | `f85107b6a1cb9c3687896d598e915cd466b5b252445c2cc51899183cf5edd761` | Current DNS docs pin includes the TCP slot-admission correction. |
| `docs/abi.md` | `01d03ed042b3abe0df81d781246aeee9c50746ad4fc22d2d46a85187aca07188` | Current ABI docs pin. |

The HEAD and parser digest matched, and the native diff is one line. Independent control-flow review confirmed baseline protocol rejection and NULL ownership on the affected exits, unchanged name-read error propagation, and ordinary result publication. Three selected CTest checks passed against the isolated corrected build. The baseline CLI passed its original loopback test against the corrected candidate shared library. The ELF export name/type list, SONAME, public layouts and runtime version match the initial candidate comparison. The exact branch correction is established by source analysis.

## Disposition

**DNS-G12-001 resolved on the pinned correction. Formal G12 BLOCKED.** The protocol-orchestrator should reflect the resolved finding and retain the prior ABI and migration assessment. Return `DNS-NATIVE-REQUEST-CONTRACT-001` to the protocol-api-designer and maintainer for DNS-G13-001 and DNS-G13-002, obtain revision-bound technical disposition and G13 approval, and record accepted treatment of the remaining synchronous error changes before formal G12 approval. G9 remains applicable, blocked and deferred under the recorded maintainer decision. G14 remains blocked. [Open request contract handoff](../../../protocol-orchestrator/native-readiness-001/handoffs/native-request-contract.md)

# G4 caller-driven query: independent binding safety review

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G4-CALLER-DRIVEN-BINDING-REVIEW-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | DNS caller-driven query, ABI 1 |
| Owner | binding-api-designer/caller-driven-query-review-001 |
| Disposition | APPROVED, scoped to binding representability |
| Candidate | `agents/protocol-api-designer/caller-driven-query-001/api-design.md`, SHA-256 `745d725174fbc430b5eb5bbb30557e0d6d6f4538103abef55a0ea47f874551de` (verified against delegation) |
| Assumption | The implementation realizes the candidate and existing approved ownership contracts. |
| Limitations | Static design review only; independent compatibility review and implementation verification remain required. |

## Gate identity and evidence

G4, native design binding-safety component. Reviewer `binding-api-designer/caller-driven-query-review-001`, Codex `/root/dns_product_g4`, is independent of candidate author `protocol-api-designer/caller-driven-query-001`, Codex `/root/dns_product_design`; I did not author or change the candidate. Review date 2026-12-07. Requested Codex Terra/medium; actual model, effort and usage are not exposed and are unknown.

Paths below are relative to `.agentic/workflows/dns-implementation-20260913/` except repository files. SHA-256 values identify the files actually examined:

- `agents/protocol-modeler/g3-disposition-partition-001/protocol-model.yaml`: `155eabcff91d1b062c509e3873dfbbc36f15be05df0f2d0506ca94635fab8700`.
- `agents/protocol-api-designer/g4-compatibility-remediation-001/api-design.md`: `69be123010e74dbaa9e1329178bc2cd37fa9b35e6de400bf8cb7db9a3a3ab520`.
- `agents/protocol-api-designer/g8-accounting-design-001/api-design.md`: `45206e6aaaaab1323af010eabe17e9ea2e19acac4c61ab5c73a8b21bd4c0b331`.
- `agents/binding-api-designer/g4-binding-safety-rereview-002/reviews/g4-binding-safety-rereview.md`: `e5ead3b0fa6e966c50b4a3ed7e0999d4001bb4e1b497629252699673b3354bb8`.
- `agents/binding-api-designer/g8-accounting-lifetime-review-001/reviews/g4-g8-accounting-binding-lifetime-review.md`: `a1add54587bd3ad5823e5999b92413afa802065e570eb8fdf74bf2def472044f`.
- `include/ratatoskr/dns.h`: `d8345a3b26b0f754d2ae1e03132e153bc45aed279229aff32c26675b0e3d7dd2`; `docs/abi.md`: `01d03ed042b3abe0df81d781246aeee9c50746ad4fc22d2d46a85187aca07188`.

## Assessment

| Criterion | Finding |
| --- | --- |
| Types and ABI | The new functions use opaque request pointers, pointer-to-immutable-byte output with `size_t` length, `uint64_t` clock output and the existing fixed-layout event. Existing public structures are unchanged. Output clearing and invalid-argument behavior support safe marshaling. Fixed-width capability bit 6 is additive. |
| Ownership and threading | The wrapper can copy the borrowed outgoing view before continuing request operations; fallback or terminal transition, destruction, and context teardown invalidate it. Same-state pending operations preserve it. Request destruction remains caller-owned; completed results transfer exactly once and borrowed records stay bounded by result lifetime. Serialize each context and attached requests, including destruction. No callback or protocol parser is required in the binding. |
| State and deadline | An absolute unsigned monotonic timestamp from the native helper avoids translating unrelated managed clock epochs. Zero disables enforcement; checked duration addition avoids overflow. Start-time timeout has no handle; subsequent timeout produces FAILED/transport/TIMEOUT and zero consumption. A clock failure preserves pending state for retry, and invalid state is distinguishable by return and initialized event. UDP input and ordered TCP input can be handed to native code without wire encoding in the wrapper. |
| Capability and loading | ABI generation alone is insufficient; resolve the pre-existing capabilities export and test bit 6 before dynamically resolving the three additive symbols on a mixed-version installation. A binding that directly links new symbols instead requires the new library at load time. Existing callers and layouts remain subject to the separate compatibility review. |
| Normal path | Initialize endpoint/options, start, copy or synchronously send the native UDP view, feed datagrams, then on fallback reacquire the TCP-framed view and feed TCP bytes honoring consumption. Check the deadline when the caller's timer wakes. Take and dispose the result and destroy the request. This uses native construction and parsing, not binding-owned DNS wire semantics. The profile remains A/IN only as explicitly scoped. |

## Disposition

**APPROVED** for the scoped binding-representability question on the exact candidate digest above. No blocking binding finding. This is not an overall G4 decision or ABI compatibility approval and does not establish that the implementation or supported-platform clocks work. The separate compatibility reviewer and orchestrator own their respective gate decisions; runtime, cleanup, timeout, exports and platform builds need the proposed implementation checks. No tests were run for this read-only design review.

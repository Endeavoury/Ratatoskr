# G13 caller-driven DNS documentation repeat review

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G13-CALLER-DRIVEN-DOC-REVIEW-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | Native DNS product documentation |
| Owner role | conformance-reviewer/caller-driven-query-doc-review-001 |
| Status | CHANGES_REQUESTED |
| Revision | Git b310acdedcee93c8545b2180b5713355f6412a7a plus exact local candidate digests below |
| Assumptions | Caller owns sockets, supplies actual peer facts, and serializes context/request use. |
| Open questions | Documentation corrections below; route via orchestrator. |
| Limitations | Source and existing evidence review only; no tests executed. Linux evidence only; G9 and non-Linux runtime deferred. |

## Gate identity

G13 native documentation repeat review, 2026-12-07. Documentation author documentation-writer/caller-driven-query-docs-001; independent reviewer conformance-reviewer/caller-driven-query-doc-review-001, Codex /root/dns_product_doc_review. Reviewer did not author the docs, design, code or tests. Requested Codex Terra/medium; actual model, effort and token usage not exposed, unknown.

## Revision-bound inputs

- docs/dns.md SHA-256 `833006b731f5e6d773244ab9ba7d0dcb741645138c4905a183a7f60b9c7bcf92`; docs/abi.md `2dfa043811810b6750ca2689f43677a059154daeba45b4486ff1244793437773`.
- include/ratatoskr/dns.h `db2cdc1112845d3ab4c4a868c6b6ee05de7eda7b2a870d13ec0a70b8e17795ee`; src/protocols/dns/dns_client.c `afe982c3765288464a09e0275513afef17b9955ca8a6f2c3d8377db363fb059c`; dns_clock.c `98d6e40f45d83ea0a57de6e92a3ce4e4a8a1c01a00a99a3cf1df49bacbf8a3e4`.
- agents/protocol-api-designer/caller-driven-query-001/api-design.md `745d725174fbc430b5eb5bbb30557e0d6d6f4538103abef55a0ea47f874551de`; agents/protocol-test-engineer/caller-driven-query-native-tests-001/test-report.md `1cfab20d3d4c987f9ad8736750e6127e0155b9e9260fa45ee8d5b5f2c4dca1b4`; agents/security-reviewer/caller-driven-query-security-001/reviews/g8-caller-driven-query.md `ac6c1992885b3e231cfbe9e25c64ac285b95190c3df18b47c6e7ecf8a29838af` (all paths under .agentic/workflows/dns-implementation-20260913/).
- Original findings: agents/conformance-reviewer/g13-native-doc-review-001/reviews/g13-native-dns.md and g13-native-doc-rereview-001/reviews/g13-native-dns-rereview.md under that workflow.

## Evidence and checks

| Criterion | Observed result and limitation |
| --- | --- |
| DNS-G13-001 outgoing bytes and correlation | Source dns_client.c:270-309 builds a single ID and question, stores the prefixed packet, and exposes the UDP slice or TCP frame; lines 331-352 match peer/ID and parser question. docs/dns.md describes the usable view, same payload after fallback and caller socket ownership. The original missing send/correlation interface is addressed. Test report covers echoed ID, question, same framed query and owned results. |
| DNS-G13-002 deadlines | dns_client.c:278-281 rejects already expired starts; lines 311-327 and 346-359 compare the stored finite deadline before valid feed processing or explicit poll, including TCP before consumption. Docs describe clock domain, zero, persistent finite deadline, explicit scheduling and timeout. Original missing implementation/description is addressed. Start expiry behavior could be made more explicit, but the stated behavior is consistent. |
| Lifetime, features, errors | Header and source support A/IN, endpoint copying, serialized access, immutable pending view, result transfer and detachment, terminal errors and TCP suffix retention. The docs describe these at the reviewed level. G8 independently approved the exact relevant implementation/test digests for local scope. |
| Fallback and limits | See DOC-FALLBACK-001 below. The prior review's explicit fallback correction is not present for the caller-driven path. |
| CLI | The documented example uses the existing CLI's blocking A-query form; existing local CLI fixture is reported passing. No new run performed. |
| Migration | See DOC-MIGRATION-001 below. The capability bit and additive symbols exist; mixed-runtime linking needs an explicit constraint. |

## Blocking findings and disposition

**DOC-FALLBACK-001:** The prior G13 rereview explicitly required the caller-driven guide to explain that only a successfully parsed matching truncated response with an available connection slot yields NEED_TCP_FALLBACK; slot refusal instead yields TERMINAL_ERROR with RESOURCE_LIMIT and RATOS_ERROR_OUT_OF_MEMORY. `docs/dns.md` discusses fallback but never provides this condition or slot-refusal outcome. `dns_client.c:331-344` verifies both branches. The separate blocking resolver paragraph does not describe this caller-driven state transition. Documentation-writer should add the qualified behavior and re-submit the exact revised candidate for independent review.

**DOC-MIGRATION-001:** `docs/abi.md` says ABI-1 consumers can detect the additive surface using the capability bit, but omits the material mixed-runtime loading constraint: a binary directly linked to newly added functions may fail to load against an older shared library before it can inspect that bit. Document a minimum compatible native library for direct linking, or dynamic lookup/version-aware loading of new symbols when old runtimes must remain supported; the bit alone cannot ensure loadability. Return to documentation-writer, with compatibility reviewer to assess the final migration wording.

**CHANGES_REQUESTED.** The original send/correlation and deadline implementation findings have revision-bound owner design, implementation and positive test evidence, but G13 cannot close while the explicit prior fallback correction and mixed-runtime guidance remain incomplete. This is a local documentation disposition, not a workflow-state change or final acceptance. G9 remains deferred, not passed; the tests and G8 do not establish non-Linux runtime behavior.

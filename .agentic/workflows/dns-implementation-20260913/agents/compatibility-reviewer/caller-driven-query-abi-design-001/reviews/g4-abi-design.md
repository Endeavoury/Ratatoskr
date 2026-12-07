# G4 caller-driven DNS ABI design review

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G4-CALLER-DRIVEN-ABI-REVIEW-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | DNS caller-driven query, ABI 1 |
| Owner role | compatibility-reviewer/caller-driven-query-abi-design-001 |
| Status | APPROVED for the assigned G4 ABI impact check |
| Revision | Candidate SHA-256 `745d725174fbc430b5eb5bbb30557e0d6d6f4538103abef55a0ea47f874551de` |
| Assumptions | Implementation follows this candidate and the existing public declarations and ownership model. |
| Open questions | Implementation evidence and release treatment remain with their assigned owners. |
| Limitations | Read-only design review. Native builds, export and layout probes, and behavior tests follow implementation. |

## Gate identity and evidence

G4 native API design, ABI impact. On 2026-12-07, `compatibility-reviewer/caller-driven-query-abi-design-001` (Codex `/root/dns_product_abi_design`) independently reviewed the design by `protocol-api-designer/caller-driven-query-001` (Codex `/root/dns_product_design`). The reviewer did not author or modify the candidate. Requested Codex Sol/medium. Actual model, reasoning effort and usage are unknown.

| Input | Exact revision |
| --- | --- |
| [Design candidate](../../../protocol-api-designer/caller-driven-query-001/api-design.md) | SHA-256 `745d725174fbc430b5eb5bbb30557e0d6d6f4538103abef55a0ea47f874551de`, verified against the delegation |
| [Binding safety review](../../../binding-api-designer/caller-driven-query-review-001/reviews/g4-caller-driven-query.md) | SHA-256 `40a6f900bf0aecf37acc90282152e5a48e1632e5070b806b8ac20960c92c60fa` |
| [Prior G12 comparison](../../g12-native-compatibility-001/compatibility-report.md) | SHA-256 `5b8aaa72f2e428df3dd57a97bbef09730dcc8193901e900095e74eaa08c092c7` |
| [G12 correction review](../../g12-sync-error-rereview-001/compatibility-report.md) | SHA-256 `be4d682e34bf7a743bc6725252f751d045a417851e0db2def253f9b4c096c4f6` |
| `include/ratatoskr/dns.h` | Git `b310acdedcee93c8545b2180b5713355f6412a7a`, SHA-256 `d8345a3b26b0f754d2ae1e03132e153bc45aed279229aff32c26675b0e3d7dd2` |
| `docs/abi.md` | SHA-256 `01d03ed042b3abe0df81d781246aeee9c50746ad4fc22d2d46a85187aca07188` |
| `src/protocols/dns/dns_client.c`, `src/protocols/dns/dns_builder.c` | Git `b310acdedcee93c8545b2180b5713355f6412a7a` |

## Compatibility assessment

| Scope | Finding |
| --- | --- |
| Declarations and binary ABI | The three new functions use the existing `RATOS_API`, `ratos_error` and opaque request types. The getter returns a borrowed pointer to immutable bytes and a native `size_t` through outputs. The clock writes a `uint64_t` and the deadline check uses the existing fixed-layout event. The current public signatures, field offsets, reserved fields, constants and ownership contracts remain intact. Private request storage can grow behind the opaque handle. Bit 6 is available in the existing `uint64_t` capability return. The design is additive within ABI 1 with the same shared-library major version. |
| Existing start and feed | The present start implementation ignores `deadline_monotonic_ns`. A nonzero value becomes operative and may return timeout at start before admission or during a valid feed before matching or consuming bytes. The initialized output and argument/state validation precede the clock check. Feed timeout uses the existing terminal transport-timeout representation and TCP consumption remains zero. A clock failure preserves pending state for retry. Zero keeps caller-managed timing and bypasses clock access. Start now also needs memory for native query construction and retention, with no handle or retained slot on failure. |
| Zero-length input | A valid empty UDP feed with an unexpired or disabled deadline retains the ignored disposition. Empty TCP input returns pending with zero consumption. A NULL pointer with zero length requires a short-circuit before the existing TCP stream path forms a source pointer or copies data. Explicit EOF reporting remains available through the transport-failure operation. |
| Fallback and ownership | UDP exposes the DNS payload. TCP fallback exposes its two-byte big-endian size followed by exactly the same payload and transaction ID. The prefix represents payload bytes and its addition fits the stated bounds. The state transition invalidates the borrowed UDP view and callers reacquire the TCP view. Callers complete asynchronous writes before advancing the request or copy to their own storage. Terminal cleanup and context teardown invalidate the view. Completed result transfer retains its existing independent ownership. |
| Capability and migration | An ABI-1 library may predate the feature. Version-flexible callers or bindings first resolve the capability export if present, test bit 6 and require all three new exports from the same loaded library before enabling the feature. Direct linking requires a library release providing those exports. Existing initialized callers can keep deadline zero and report their own expiry. Callers selecting a nonzero deadline use the native monotonic sample plus a checked duration and handle timeout at start or feed. Migration guidance should call out that previously ignored nonzero values become active. |
| Synchronous callers | Enforcement is confined to the caller-driven start, feeds and explicit deadline check. The synchronous per-transport timeout and existing CLI and binding call paths retain their present contract for this design delta. Earlier G12 release questions on synchronous resource admission, error routing and private symbols are separate. |

## Disposition

**APPROVED.** The pinned design can proceed to private implementation and additive public header declarations under the orchestrator's implementation assignment. No design change is required before implementation. Verify preservation of existing public symbols, layouts and synchronous behavior, availability of all new exports with the capability bit, platform clock behavior and request transitions against the implementation. This disposition covers G4 ABI design only. Formal G12 follows implementation and documentation evidence, and G9 remains deferred. No tests or builds ran for this preflight.

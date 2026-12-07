# Linux compatibility of the DNS product candidate

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G12-CALLER-DRIVEN-COMPATIBILITY-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | Native DNS and existing CLI on Linux x86-64 |
| Owner role | compatibility-reviewer/caller-driven-query-compatibility-001 |
| Status | Linux ABI continuity verified. Formal G12 BLOCKED. |
| Revision | Baseline Git `42b0611efa90e4b62f06d07cca64044ae9f090a7`; candidate Git `b310acdedcee93c8545b2180b5713355f6412a7a` plus exact local changes pinned in the implementation report and gate record. |
| Source artifacts | [Exact revisions and evidence](reviews/g12-caller-driven-query.md) |
| Assumptions | Supported native ABI is the surface in `include/ratatoskr/`. The Git baseline is a workflow reference. |
| Open questions | Maintainer acceptance and release documentation for existing synchronous behavior changes. |
| Limitations | Local Linux x86-64. No new build, binding/package run, non-Linux runtime, or full G9. |

## ABI and C source

- Compared the isolated baseline ELF and installed candidate ELF with `nm -D --defined-only` and `readelf`. All 45 baseline dynamic symbol names and types remain present, including all 37 supported baseline functions. Candidate has 67 dynamic definitions and 56 supported functions. The full baseline comparison includes 19 new public functions and three private helpers. The caller-driven delta from `b310acde` specifically adds `ratos_dns_request_get_query`, `ratos_dns_monotonic_now_ns`, and `ratos_dns_request_check_deadline`. Both files are ELF64 x86-64 with SONAME `libratatoskr.so.1`. The public version header retains ABI 1 and product 0.1.0.
- The installed headers match current source and the isolated baseline headers match the baseline Git tree. All 37 baseline declarations match after whitespace and comment normalization. The old query-options field declarations and order are identical. The prior Linux layout probe reported size 32, alignment 8 and offsets 0, 8, 16, 18, 20, 24 and 25. Relative to the immediate source baseline, request options, endpoint, event and limits layouts are unchanged. Existing capability bits and numeric constants keep their values. The previous finding on changed signatures of private transport helpers remains applicable to consumers of those private exports. [Prior G12 recheck](../g12-sync-error-rereview-001/compatibility-report.md)
- Independently reran the prebuilt C11 installed API check, linked to the installed SONAME with its product-library RUNPATH. Exit 0. The installed shared library is byte-identical to the local Release library. Existing Release and sanitizer results were 6/6 in the packet, with sanitizer 6/6 in the retained log. The current Release last log retains one focused passing run. The packet also records candidate and baseline CLI success with the existing local UDP-to-TCP fixture against the installed library.

## Behavior, loading and bindings

The existing synchronous function's successful result ownership is intact. The pinned parser correction still resolves DNS-G12-001. The caller-driven API gives C and FFI consumers an immutable borrowed outgoing buffer during the current pending state, with caller-owned request and result lifetimes. Zero still disables deadline enforcement for existing callers. Finite values now enforce a monotonic deadline at start, explicit polling and valid receive operations. A caller migrating from the prior advisory field should use the native monotonic sample and arrange an explicit deadline poll at its timer wake-up. Existing blocking use continues through the same ABI.

The current guides describe fallback admission, state and buffer lifetime, and the finite deadline behavior. They also document that new directly linked applications need a library exporting the three functions. Mixed ABI-1 runtimes require capability bit 6 and dynamic resolution or version-aware loading. This is additive under the existing ABI policy and requires no ABI major increment. Existing CLI and bindings have no source changes. The independent G4 binding review establishes how FFI consumers can use the addition. Binding runtime/package compatibility was outside this assessment, and synchronous error returns can surface through existing bindings. [Corrected G13 evidence](../../conformance-reviewer/caller-driven-query-doc-rereview-001/reviews/g13-caller-driven-query-rereview.md), [G4 binding review](../../binding-api-designer/caller-driven-query-review-001/reviews/g4-caller-driven-query.md)

The earlier synchronous behavior findings still require release treatment. Message-wide expansion/traversal budgets can reject responses previously accepted. A record-count rejection moved from `RATOS_ERROR_PROTOCOL` to `RATOS_ERROR_OUT_OF_MEMORY`, with default CLI exit routing changing from 5 to 1. Synchronous OPT/type-41 handling now rejects it as an unsupported extension, which routes to CLI exit 6. The maintainer already selected the current defaults. The product and release owner still needs to accept the observable changes and record their version/migration treatment. This review supplies scoped Linux compatibility evidence for the PR. Formal G12 stays blocked, and deferred G9 and non-Linux evidence remain outstanding for their applicable scopes. G14 remains blocked. [Initial behavior comparison](../g12-native-compatibility-001/compatibility-report.md), [Maintainer decision](../../protocol-orchestrator/native-readiness-001/decisions/g9-deferral.md)

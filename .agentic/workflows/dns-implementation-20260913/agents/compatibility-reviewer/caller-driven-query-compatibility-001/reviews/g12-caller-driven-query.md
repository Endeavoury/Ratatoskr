# G12 caller-driven DNS compatibility review

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G12-CALLER-DRIVEN-GATE-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | Native DNS product on Linux x86-64 |
| Owner role | compatibility-reviewer/caller-driven-query-compatibility-001 |
| Status | BLOCKED for formal G12. Local Linux ABI continuity verified. |
| Revision | Git `b310acdedcee93c8545b2180b5713355f6412a7a` plus pinned local changes below |
| Source artifacts | [Compatibility report](../compatibility-report.md) and exact inputs below |
| Assumptions | Public native ABI is the installed header surface. |
| Open questions | Maintainer release treatment of synchronous resource and unsupported-extension returns. |
| Limitations | No new build, binding/package certification, non-Linux runtime, full G9 or release acceptance. |

## Gate identity

G12 applies to native DNS compatibility. Review date 2026-12-07. Reviewer `compatibility-reviewer/caller-driven-query-compatibility-001` (Codex `/root/dns_product_compat`) is independent of the API, implementation, native test and documentation authors. Codex Sol/medium requested. Effective settings and usage unknown.

## Exact inputs

| Input | SHA-256 |
| --- | --- |
| [API design](../../../protocol-api-designer/caller-driven-query-001/api-design.md) | `745d725174fbc430b5eb5bbb30557e0d6d6f4538103abef55a0ea47f874551de` |
| [G4 binding review](../../../binding-api-designer/caller-driven-query-review-001/reviews/g4-caller-driven-query.md) | `40a6f900bf0aecf37acc90282152e5a48e1632e5070b806b8ac20960c92c60fa` |
| [G4 ABI review](../../caller-driven-query-abi-design-001/reviews/g4-abi-design.md) | `09ba87dc65a05da5d0d087a3394ee2199a55d245e7e7beab86c412b14e727f41` |
| [Implementation report](../../../c-protocol-implementer/caller-driven-query-implementation-001/implementation-report.md) | `5e99882b1c0562d28e9490fdff080e9095c23df5e03b2c75e45eb3aaabcd682b` |
| [G7 review](../../../protocol-test-engineer/caller-driven-query-native-tests-001/reviews/g7-caller-driven-query.md) | `c6fca8bacce95d96fb164912fccc6c2fb46e4f763f8dd5c9d7947c2267074d8f` |
| [G8 review](../../../security-reviewer/caller-driven-query-security-001/reviews/g8-caller-driven-query.md) | `ac6c1992885b3e231cfbe9e25c64ac285b95190c3df18b47c6e7ecf8a29838af` |
| [Corrected G13 review](../../../conformance-reviewer/caller-driven-query-doc-rereview-001/reviews/g13-caller-driven-query-rereview.md) | `3ccef5a9d5295fcae1a600dae13ffdfa9a2ceaa0c9b8894096bd495a80ce2608` |
| [Prior G12 recheck](../../g12-sync-error-rereview-001/reviews/g12-sync-error-rereview.md) | `3a042d0121344a8e234ceeb7d50a06c226f767401f08d729e2fdce2d7fcf96bb` |
| `include/ratatoskr/dns.h` | `db2cdc1112845d3ab4c4a868c6b6ee05de7eda7b2a870d13ec0a70b8e17795ee` |
| `src/protocols/dns/dns_parser.c` | `296460011befc2cf52fe780e9e2e15a6f4ff186b7f1b9c7056ecace2e6ea2147` |
| `docs/abi.md` | `cdb3f4134bc4ccc7d73299558789033947ca2c80997678a83e6bdc2b04477d3b` |
| `docs/dns.md` | `26583be6f8d172e4f6d51a1fd8d523834759ace5f960b4ea60ced0c590ce8b61` |
| `build/abi-comparison.C425e3/baseline/libratatoskr.so.1` | `52e232db868cfd9188ba46653141f83613a9e5e406fd85f90159929fadcd4e8d` |
| `build/product/lib/libratatoskr.so.1` | `2581f1fd443300ecb483e82e57e32c2c567c008674d662f763395ab9987c8d91` |
| `build/abi-comparison.C425e3/installed-api-check` | `9d6f04fb8992b34da401d874e272dd57e6bcc5c55c0e611f237e4b562cc60f0e` |

Verified the other native implementation file digests against the implementation report. The isolated baseline headers match Git `42b0611efa90e4b62f06d07cca64044ae9f090a7`.

## Evidence and checks

| Criterion | Observed result | Limitation |
| --- | --- | --- |
| ELF exports and loader identity | 45 retained baseline dynamic definitions by name and type, 67 in candidate. Three new public functions in the caller-driven delta. Same SONAME `libratatoskr.so.1`. | Linux x86-64 artifacts. |
| Public declarations and layouts | All 37 baseline declarations and the existing query-options fields match. The immediate delta retains all public struct declarations. Installed C11 smoke binary passed against the pinned installed shared library. | Historical layout-probe results are prior evidence. |
| Runtime and migration | Prior local CLI and native results support normal successful operations. G13 approves the exact migration notes covering finite deadlines and mixed ABI-1 loading. | CLI fixture and full suites read from existing evidence. |
| Release behavior | DNS-G12-001 remains resolved. Resource-admission and error/exit changes and unsupported-extension behavior still require release treatment. | Maintainer decision pending. |

## Disposition

**Formal G12 BLOCKED. Linux x86-64 public ABI and existing C declarations verified for the pinned local candidate.** Forward the evidence to the protocol-orchestrator for the PR. The maintainer owns acceptance and release documentation for the outstanding synchronous behavior changes. Re-review formal G12 after a recorded, revision-bound decision and associated documentation. G9 is applicable, blocked and deferred under the existing decision. G14 stays blocked.

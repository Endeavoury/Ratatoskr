# Independent native DNS compatibility assessment

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G12-NATIVE-COMPATIBILITY-WORKSPACE-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | Native C ABI and DNS behavior |
| Owner role | compatibility-reviewer/g12-native-compatibility-001 |
| Status | CHANGES_REQUESTED |
| Revision | Candidate `b310acdedcee93c8545b2180b5713355f6412a7a`, baseline `42b0611efa90e4b62f06d07cca64044ae9f090a7` |
| Source artifacts | [Delegation](../../protocol-orchestrator/native-readiness-001/delegations/compatibility-reviewer-g12-native-compatibility-001.md), [G12 record](reviews/g12-native-dns.md) |
| Assumptions | The workflow baseline defines the compatibility reference. |
| Open questions | See [the report](compatibility-report.md). |
| Limitations | Linux x86-64 local assessment. |

Commands ran in `/mnt/development/Codex/Ratatoskr-dns-implementation-20260913`. The only writable repository paths were this README, `compatibility-report.md`, `reviews/g12-native-dns.md`, and `completion-report.md`. Archives and builds were isolated in `/tmp/ratatoskr-g12-native.OL6Hy6`. The reviewer was Codex `/root/dns_compatibility`, independent of the source, design, and documentation authors. The protocol-orchestrator owns shared state and return routing.

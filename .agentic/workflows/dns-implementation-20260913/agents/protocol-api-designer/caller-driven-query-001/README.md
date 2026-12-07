# Caller-driven DNS query design assignment

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-CALLER-DRIVEN-QUERY-WORKSPACE-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | Native DNS request API |
| Owner | protocol-api-designer/caller-driven-query-001 |
| Status | READY_FOR_REVIEW |
| Revision | Workspace contents and design digest are recorded in [the completion report](completion-report.md). |
| Source | [Orchestrator delegation](../../protocol-orchestrator/dns-product-001/delegations/protocol-api-designer-caller-driven-query-001.md), SHA-256 `081af77b8d5701201f4ad6fb813d154eec6a32775bc2521dfa974329cdaf55df` |

Command working directory is `/mnt/development/Codex/Ratatoskr-dns-implementation-20260913`. The workspace is `.agentic/workflows/dns-implementation-20260913/agents/protocol-api-designer/caller-driven-query-001/`.

The assignment covers the minimum native ABI 1 design for getting an outgoing DNS query and enforcing an absolute request deadline. The assigned files are this workspace README, [the design](api-design.md), and [the completion report](completion-report.md). Source, public headers, tests, bindings, and shared workflow records are read-only inputs. Return the design to `protocol-orchestrator/dns-product-001` for independent review.

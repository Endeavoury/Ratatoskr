# DNS G9 deferral and remaining native work

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G9-DEFERRAL-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | Native DNS at b310acdedcee93c8545b2180b5713355f6412a7a |
| Decision owner | Maintainer, recorded by protocol-orchestrator/native-readiness-001 |
| Status | APPROVED for scheduling and product scope |
| Source artifacts | Maintainer instructions in this session and the [resource-policy handoff](../../g9-resource-policy-escalation-001/handoffs/dns-g9-resource-policy-to-maintainer-001.md) |
| Open questions | Cause and independent disposition of the historical record-target resource failure |
| Limitations | G9 and final engineering acceptance remain open |

The maintainer selected the current DNS resource defaults and the existing 1024 MiB campaign cap. The maintainer then deferred G9 execution and directed the workflow to continue. The remaining in-scope work is native DNS documentation, its independent G13 review, and G12 compatibility assessment, in sequence. Prior native approvals and local deterministic test evidence are available to these assignments.

G9 remains applicable and blocked. Its existing failure evidence stays in history. Future validation must use offline defensive checks of repository-owned code and fixtures. Retain check results and aggregate resource measurements in new evidence. Any corrective implementation requires a scoped assignment and its applicable independent reviews. Final G14 acceptance remains dependent on independently accepted G9 evidence.

Existing binding code remains outside this native scope. The documentation stage consumes approved native verification and security evidence. Its review and the compatibility review can proceed under this scheduling decision.

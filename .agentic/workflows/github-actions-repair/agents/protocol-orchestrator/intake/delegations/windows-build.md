# Windows native build repair

ACTIVE ROLE: c-protocol-implementer

Workflow github-actions-repair, assignment windows-build. Read AGENTS.md,
.hermes/skills/c-protocol-implementer/SKILL.md, docs/agentic/DIRECTORIES.md,
HANDOFFS.md, MODEL_POLICY.md, relevant native lifecycle and gate contracts,
and github-actions-repair/request.md. The previous DNS G6 record is referenced
in dns-implementation-20260913/workflow-state.yaml and supplies the existing
implementation baseline. This is a build repair over existing behavior.

Work from /mnt/development/Codex/Ratatoskr at baseline 589fa40. The assignment
owns only src/CMakeLists.txt and src/protocols/dns/dns_client.c. Use
.agentic/workflows/github-actions-repair/agents/c-protocol-implementer/windows-build/
for implementation and completion reports.
Every other file is read-only. Report any prerequisite needing another writer.

Diagnose the Windows build failure in Actions run 48185467694, job 147899218101.
The public annotations report an undeclared rand_s, and there is a likely MSVC
archive collision between the shared import library and the static library
because both target the same ratatoskr.lib. Correct both when supported by
evidence. Preserve the shared DLL/import library basename, standalone static
packaging where practical, Linux/macOS output names, and the DNS/ABI contract.
Do not alter tests. Run local native checks and the strongest feasible Windows
build check. Report exact validation and limitations to the orchestrator.
Do not push. The orchestrator owns GitHub run coordination.

Policy requests gpt-5.6-terra medium. That model is unavailable in Codex
collaboration, which is using gpt-6.1-terra medium. Runtime token counts are
unknown. Use one evidence-driven correction and hand unresolved issues back
to the orchestrator. No further delegation.

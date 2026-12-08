# Repair native test execution

| Field | Value |
| --- | --- |
| Artifact | native-cli-repair-tests |
| Owner | protocol-orchestrator/intake |
| Status | IN_PROGRESS |
| Revision | 525512ecea2226bf729337ee04b2ea9e54fd245f |
| Target | Native CTest harness |

ACTIVE ROLE: protocol-test-engineer

Use the repository root `/mnt/development/Codex/Ratatoskr` as the command working directory and `.agentic/workflows/native-cli-repair/agents/protocol-test-engineer/native-tests/` for reports. Read AGENTS.md, `.hermes/skills/protocol-test-engineer/SKILL.md`, the shared handoff and directory contracts, and the applicable security and review guidance. G0 scope is in `.agentic/workflows/native-cli-repair/request.md`. Approved baseline G7 evidence is indexed in `.agentic/workflows/dns-implementation-20260913/workflow-state.yaml`, including the configured-limits review by assignment g7-configured-limits-rereview-003. The native implementation and test baselines are at the revision above.

Release compiles the older assert-based test targets with NDEBUG and may omit the calls being tested. Fix in `tests/CMakeLists.txt` as the sole writer, keeping assertions enabled in all native test targets across MSVC and GNU-like compilers. Check whether the existing configured-limits regression suite can be registered as a Unix-only test and run within a finite timeout. Keep expectations and production code read-only. You may adjust the named configured-limits harness only if CTest exposes a concrete harness bug and the fix preserves all assertions. Do not write CLI targets, test fixtures, public headers, workflow root state or any other shared files.

Acceptance evidence includes clean Linux Debug and Release CTest results in separate `build/native-repair-tests-*` directories and confirmation that Release assertions execute. Record results and precise file revisions in `test-report.md` and `completion-report.md` under the assignment workspace. Handoff is to the orchestrator and independent reviewer. Stop and report any upstream expectation conflict. No further delegation.

Requested model and effort are gpt-5.6-terra / medium per MODEL_POLICY.md. The agent inherits the active Codex runtime. Effective model and effort are unknown. No user cap was supplied. Allow one evidence-driven correction and report any remaining failure to the orchestrator.

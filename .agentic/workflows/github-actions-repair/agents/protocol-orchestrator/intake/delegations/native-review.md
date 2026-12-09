# Independent native build verification

ACTIVE ROLE: protocol-test-engineer

Workflow github-actions-repair, assignment native-review. Read AGENTS.md,
.hermes/skills/protocol-test-engineer/SKILL.md, directory and handoff contracts,
MODEL_POLICY.md, and this work item's request and state. Work from
/mnt/development/Codex/Ratatoskr. The writer for this independent G7 review owns
only .agentic/workflows/github-actions-repair/agents/protocol-test-engineer/native-review/.
All source, tests, and other agents' artifacts are read-only.

Review src/CMakeLists.txt and src/protocols/dns/dns_client.c against 589fa40,
the windows-build report, and the unchanged test suite. Verify the MSVC archive
collision is removed and the CI Release tests still exercise the existing
assertions and CLI fixture. Run an independent Linux Release build/CTest and
review the Windows result for CI run 48400056543 tied to candidate 575720e.
Use build/github-actions-native-review for local build output. If the hosted
run is pending, report local findings early and register that limitation until
it completes. Record exact inputs and checks in test-report.md, reviews/g7.md,
and completion-report.md. Return to the orchestrator. Do not edit or push code.

Policy requests gpt-5.6-terra medium. Codex uses gpt-6.1-terra medium because
the policy model is unavailable. Runtime token counts are unknown. Limit
retries to one evidence-driven correction and report any blocking finding.
No further delegation.

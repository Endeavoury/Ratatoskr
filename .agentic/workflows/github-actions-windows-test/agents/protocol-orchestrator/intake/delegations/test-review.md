# Independent deadline test review

ACTIVE ROLE: protocol-test-engineer

Workflow github-actions-windows-test, assignment test-review. Read AGENTS.md,
.hermes/skills/protocol-test-engineer/SKILL.md, directory and handoff contracts,
MODEL_POLICY.md and the work item request and state. Work from
/mnt/development/Codex/Ratatoskr. This independent reviewer may write only
`.agentic/workflows/github-actions-windows-test/agents/protocol-test-engineer/test-review/`.
All code, test sources, and other reports are read-only.

Check that the diff removes the throughput-dependent loop counter
without weakening any protocol assertion or the existing ten-second CTest
timeout. The failure is public in GitHub run 48404062364. Verify the review
candidate's source digest and local CTest report, and check both Windows
repeat jobs in 48404435875. Use public GitHub HTML as the anonymous REST
API is rate-limited. Record the G7 decision in reviews/g7.md and a completion
report and send disposition to the orchestrator. Report issues promptly.
Do not push. Use gpt-6.1-terra medium because the policy model
gpt-5.6-terra medium is unavailable. Runtime token counts are unknown.
No further delegation.

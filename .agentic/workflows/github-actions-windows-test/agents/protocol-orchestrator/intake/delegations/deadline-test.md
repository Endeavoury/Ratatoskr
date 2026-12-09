# Make the deadline test independent of clock-read speed

ACTIVE ROLE: protocol-test-engineer

Workflow github-actions-windows-test, assignment deadline-test. Read AGENTS.md,
.hermes/skills/protocol-test-engineer/SKILL.md, directory and handoff contracts,
MODEL_POLICY.md and the work item request. Work from /mnt/development/Codex/Ratatoskr.
The single writer may modify tests/dns/dns_caller_driven_tests.c and its reports
in .agentic/workflows/github-actions-windows-test/agents/protocol-test-engineer/deadline-test/.
All other files, including CMake timeout and native code, are read-only.

Reproduction is GitHub run 48404062364 at f2a20dc. The Windows CTest output
reports the failing counter assertion in wait_until, independent of the
actual deadline. Remove the arbitrary iteration limit, leaving the monotonic
deadline and existing CTest timeout as the bounds. Keep every semantic
assertion and deadline case. Run Linux CTest and report the candidate
promptly for the orchestrator's repeated Windows test. Record test-report.md
and completion-report.md. Do not push. Hand off to an independent test review
and the orchestrator. Use gpt-6.1-terra medium because the requested policy
model gpt-5.6-terra medium is unavailable. Runtime token counts are unknown.
No further delegation.

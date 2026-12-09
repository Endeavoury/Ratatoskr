# Specialist completion

ROLE: protocol-test-engineer/native-review
STATUS: READY_FOR_REVIEW
SUMMARY: Independent G7 native review approved for candidate 575720e; local Release 7/7 and hosted Windows native build/test steps passed. Overall CI is not passing: Windows managed test failed and dependent NuGet smoke skipped.
ARTIFACTS CREATED: test-report.md, reviews/g7.md, completion-report.md in this assignment workspace.
ARTIFACTS MODIFIED: none outside assignment workspace; local build output in build/github-actions-native-review.
DECISIONS MADE: G7 APPROVED for scoped native repair; see reviews/g7.md.
OPEN QUESTIONS: Windows case-level CTest and fixture discovery not established from job-step API; orchestrator owns investigation of managed failure.
BLOCKERS: No scoped G7 blocker; overall acceptance blocked by Windows managed test failure and skipped NuGet smoke.
HANDOFF REQUIRED: orchestrator: route managed failure to responsible owner and rerun required CI and package smoke; confirm success before G14.
RECOMMENDED NEXT ROLE: protocol-orchestrator for failure routing and remaining gates.
WORKING DIRECTORIES: /mnt/development/Codex/Ratatoskr; workspace .agentic/workflows/github-actions-repair/agents/protocol-test-engineer/native-review; no shared source changed.
VALIDATION EVIDENCE: test-report.md records commands, revisions, results, and limits.
MODEL / REASONING USED: requested gpt-5.6-terra medium; packet states fallback gpt-6.1-terra medium; actual runtime metadata unknown.
USAGE AND ESCALATIONS: one review attempt, no corrective retry; tokens and spend unknown.

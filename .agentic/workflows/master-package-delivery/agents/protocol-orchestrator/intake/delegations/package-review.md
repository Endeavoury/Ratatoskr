# Package compatibility review

ACTIVE ROLE: compatibility-reviewer

Read AGENTS.md, the role skill, its required repository contracts, and the active
master-package-delivery request/state. Review the release pipeline candidate
against d9852dd666696ebe05990f4488e81cd34b66c187 and the binding report when ready.
Use /mnt/development/Codex/Ratatoskr as command working directory.

Read source only. Write review and completion in
.agentic/workflows/master-package-delivery/agents/compatibility-reviewer/package-review/.
Evaluate version and tag routing, same-commit gates, all expected runtimes and
metadata, safe retries/partial publishes, registry setup and documented
compatibility effects. Cross-check source revisions, each applicable package,
and verification limitations. Report actionable findings immediately. Record
independent G12 under reviews/g12.md and hand off to the orchestrator.
No production edits, remote writes or further delegation. Record requested
gpt-5.6-sol medium and the inherited Codex route as unverified when unavailable.

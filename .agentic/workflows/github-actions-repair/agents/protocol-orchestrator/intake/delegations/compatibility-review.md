# Independent build and packaging compatibility review

ACTIVE ROLE: compatibility-reviewer

Workflow github-actions-repair, assignment packaging-compatibility. Read
AGENTS.md, .hermes/skills/compatibility-reviewer/SKILL.md, docs/abi.md,
docs/publishing.md, directory and handoff contracts, MODEL_POLICY.md, and the
work item request and state. Work from /mnt/development/Codex/Ratatoskr.
The review writer owns only .agentic/workflows/github-actions-repair/agents/compatibility-reviewer/packaging-compatibility/.
All production and packaging source, tests, and other reports are read-only.

Review src/CMakeLists.txt, src/protocols/dns/dns_client.c and
.github/workflows/package.yml against 589fa40 and the windows-build and
release-packages reports. Check consumers of the native target names and
installed artifacts, including the static-only Windows Conan recipe,
DLL staging, and package publication conditions. Characterize any filename
compatibility effect precisely. Check GitHub run 48400056257 for the
release assembly when available and record any limitations while it runs.
Produce compatibility-report.md, reviews/g12.md and completion-report.md
with an independent disposition and hand them to the orchestrator.
Do not edit source, push, or publish.

Policy requests gpt-5.6-sol medium. Codex uses gpt-6.2-sol medium because
the policy model is unavailable. Runtime token counts are unknown. Limit
retries to one evidence-driven correction and report blocking findings.
No further delegation.

# Publishing guide review

ACTIVE ROLE: conformance-reviewer

Workflow github-actions-repair, assignment package-doc-review. Read AGENTS.md,
.hermes/skills/conformance-reviewer/SKILL.md, directory and handoff contracts,
MODEL_POLICY.md and the work item request. Work from /mnt/development/Codex/Ratatoskr.
Write only the independent G13 record and completion report under
.agentic/workflows/github-actions-repair/agents/conformance-reviewer/package-doc-review/.
All other files are read-only.

Compare the one-line docs/publishing.md correction with the canonical
PackageId property in bindings/dotnet/src/Ratatoskr/Ratatoskr.csproj and
the existing behavior in .github/workflows/package.yml. Verify the guide's
publication conditions are unaffected and the canonical artifact name is
accurate. Give a disposition bound to current candidate hashes and hand off
to the orchestrator. Do not edit the guide or push.

Policy requests gpt-5.6-terra medium. Codex uses gpt-6.1-terra medium because
the policy model is unavailable. Runtime token counts are unknown. No further
delegation.

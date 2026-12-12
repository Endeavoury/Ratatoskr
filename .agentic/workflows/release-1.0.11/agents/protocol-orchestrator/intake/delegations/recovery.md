# Stable release publication recovery

ACTIVE ROLE: binding-implementer

Work in /mnt/development/Codex/Ratatoskr/build/release-1.0.11-recovery, an isolated
worktree at b80adaa737e44f9d63f09f92d6007b2908df2e63 on release/recover-v1.0.11.
Read AGENTS.md and applicable role instructions. Sole build source write path in
that worktree is .github/workflows/recover-v1.0.11.yml. In the main worktree keep
work records under .agentic/workflows/release-1.0.11/agents/binding-implementer/recovery/.
Do not modify master, stable tag, existing release workflow or remote state.

Build a narrowly scoped recovery workflow triggered only by push to the recovery
branch. Use contents:write and actions:read in the job. Verify its artifact source
is the stable tag run 48974036535 and commit and tag point to b80adaa. Confirm all
builds passed and the only failure was the GitHub release job. Download the
matching release artifacts from that run, validate the named NuGet and npm files,
and retry GitHub Release creation using the existing immutable stable tag.
Avoid moving the tag. Use explicit GH_REPO, verify-tag, fail-visible annotations
for command errors, and no credentials output. You may retrieve the failed
original publish step logs with the workflow token for sanitized diagnostics,
where safe. Account for an existing draft if needed. No live registry actions.

Report candidate promptly. The orchestrator owns review, push, monitoring and
publication. Requested gpt-5.6-terra low, inherited actual settings unverified.

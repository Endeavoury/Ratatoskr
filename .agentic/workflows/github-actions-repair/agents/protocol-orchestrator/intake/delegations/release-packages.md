# Release artifact pipeline verification

ACTIVE ROLE: binding-implementer

Workflow github-actions-repair, assignment release-packages. Read AGENTS.md,
.hermes/skills/binding-implementer/SKILL.md, docs/agentic/DIRECTORIES.md,
HANDOFFS.md, MODEL_POLICY.md, BINDING_LIFECYCLE.md, docs/publishing.md, and
github-actions-repair/request.md. Approved existing binding behavior and
packaging contracts at 589fa40 are inputs. Targets are the existing NuGet,
Maven, Python, Node, Rust, Ruby, and Dart artifact jobs.

Work from /mnt/development/Codex/Ratatoskr at baseline 589fa40. The assignment
owns only the binding packaging jobs of .github/workflows/package.yml for
reproduced failures, plus its report and completion in
.agentic/workflows/github-actions-repair/agents/binding-implementer/release-packages/.
All other paths, including native matrix and publication conditions, are
read-only. Use ignored build output or temporary files for validation.

Inspect and exercise the current assembly/staging commands where practical.
The latest runs under this workflow filename predate the current
Ratatoskr package pipeline. Look for actual release job failures, including
wheel staging, Maven outputs, and the ecosystem commands. Send early
findings to the orchestrator to inform the GitHub dry run. Minimize any edits
to fixes supported by evidence. Preserve publication policy, supported
runtimes, public package metadata, and the native ABI. Verify the resulting
artifacts and write a binding/completion report. Do not push or publish.
Report changes needed outside the sole allowed shared file.

Policy requests gpt-5.6-terra low. That model is unavailable in Codex
collaboration, which is using gpt-6.1-terra low. Runtime token counts are
unknown. Use one evidence-driven correction and hand unresolved issues back
to the orchestrator. No further delegation.

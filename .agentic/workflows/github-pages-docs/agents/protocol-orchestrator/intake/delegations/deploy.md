# Documentation build and Pages delivery

ACTIVE ROLE: binding-implementer

Use a separately scoped CI delivery assignment to package and publish the
documentation site and binding guide bundle. Read AGENTS.md, the role skill,
required contracts, and the request, manifest and site packet. Command root is
/mnt/development/Codex/Ratatoskr. Sole source write path .github/workflows/docs.yml.
Other tracked paths are read-only. Record artifacts in
.agentic/workflows/github-pages-docs/agents/binding-implementer/deploy/.

Create a self-contained GitHub Pages Actions workflow. Build on pull requests
and on relevant master pushes, and support workflow_dispatch. Production
deployment only on master, using official GitHub Pages actions, a separate
minimal-privilege deploy job and the github-pages environment. Build PRs without
write access or requiring Pages API permission. Site author will provide
`bash docs/site/prepare.sh build/pages-source`; use Jekyll static build with
that source, output under build, configure the GitHub project base path using
supported inputs. Upload only rendered site output. The deployment trigger
paths must cover canonical docs and binding README changes. Preserve existing
CI/CD files and all worktree edits. Validate actions syntax and report the
required one-time Pages setting and exact base-path handling. No remote writes.

Return binding-report.md, completion-report.md and workflow revision to
orchestrator. No further delegation. Requested gpt-5.6-terra low per policy.
Inherited Codex route and effort unverified.

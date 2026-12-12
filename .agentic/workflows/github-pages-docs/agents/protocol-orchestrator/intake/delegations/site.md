# Documentation site

ACTIVE ROLE: documentation-writer

Read AGENTS.md, the active role skill, its required contracts, the request and
manifest under .agentic/workflows/github-pages-docs and repository docs/bindings.
Work from /mnt/development/Codex/Ratatoskr. You own docs/site/ and the root README.md
solely for the documentation discovery link. Keep pre-existing docs and any
worktree edits elsewhere read-only. Work records belong in
.agentic/workflows/github-pages-docs/agents/documentation-writer/site/.

Build a polished accessible static Jekyll GitHub Pages site using its official
build action image and no tracked new dependencies. The site lives in docs/site/.
Provide home, Implementation, Protocols, Languages and Packages as clear routes,
using shared layout and independent data inventories. Document DNS's canonical
C module and architecture, and include existing language guides and accurate
package identities. Use baseurl-safe links. Distinguish built or intended packages
from verified live registry availability. Show the authoritative repo content
directly on-site where practical rather than reproducing Markdown.

Implement the source staging script at docs/site/prepare.sh. Called from repo
root with one required workspace-relative destination under build/, e.g.
`bash docs/site/prepare.sh build/pages-source`. Copy the site templates and
stage canonical existing docs/*.md and bindings/*/README.md with original
relative paths under the site source (docs/... and bindings/...). Use Jekyll
relative-links for links between staged Markdown. Where a published article points
outside the staged site, resolve to its real GitHub source URL or exclude
unneeded internal docs safely. The exact mechanism is yours to choose. Coordinate
with deploy owner. Do not copy native implementation into generated site.
Write a local build and extension guide in docs/site/README.md with exact actions
settings and a Pages discovery link in root README. No remote writes.

Deliver site, documentation-report.md and completion-report.md with validation
evidence. Handoff to orchestrator for G13. No further delegation. Requested model
gpt-5.6-luna low per policy, inherited Codex route and effort unverified.

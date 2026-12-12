# Recovery of v1.0.11 release publication

The stable release run 48974036535 built all five verified package artifact
groups. The GitHub release job was its only failed job. The remote annotated tag
resolves to the same commit, `b80adaa737e44f9d63f09f92d6007b2908df2e63`. The
NuGet, npm and PyPI registry jobs were skipped. The public job checks showed exit
status 1 without the inner command error. Unauthenticated log access returned
HTTP 403.

The workflow previously merged the package groups and passed `artifacts/*` to
the GitHub CLI. The Maven artifact paths have separate Java and Kotlin target
directories. GitHub's upload action preserves hierarchy under the common
ancestor, allowing directories through the top-level wildcard. Both corrected
workflows collect regular files at any depth and validate unique basenames
before sending them to GitHub. The permanent job now keeps download groups
separate so basename validation can detect collisions before any overwrite.

The one-off recovery is restricted to the canonical repository and the recovery
branch. It verifies the tag commit, source run, and job conclusions, downloads
five exact artifact IDs with Actions read access, verifies the named NuGet and
npm files, and uses the existing tag to create or finish the release. It can
recover an existing draft or upload a failed starter asset. Its diagnostic step
only emits static summaries of recognized error signatures. It does not expose
the original build log.

| File | Worktree | SHA-256 |
| --- | --- | --- |
| `.github/workflows/recover-v1.0.11.yml` | `build/release-1.0.11-recovery` | `837d28e3257e57585bcbb4d5259607ad1c9ceefe37e8dbc6eaa60840dcf0d823` |
| `.github/workflows/package.yml` | Repository root | `23035dae2ed1c8819be5af00558792d3b1496734939e3bfcce7fe00a73b6866c` |

Actionlint and diff checks passed. Seven flat release shell scenarios passed,
and local nested Maven fixtures confirmed stable creation, preview creation,
resume, and separate recovery publication. Duplicate and invalid basenames
were rejected before invoking the GitHub CLI. The fixture used shell mock
commands for remote writes. GitHub-hosted authorization and live publication
belong to the orchestrator's run. No remote writes were made in this assignment.

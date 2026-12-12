# Stable release publication recovery review

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | release-1.0.11-publication-recovery-review |
| Workflow ID | release-1.0.11 |
| Target | component/release-1.0.11 |
| Owner role | compatibility-reviewer/compatibility |
| Status | APPROVED |
| Revision | 1 |
| Source artifacts | Recovery workflow and permanent package workflow at the revisions below |
| Assumptions | The authorized publisher runs the reviewed recovery branch workflow with its repository token |
| Open questions | No blocking review findings |
| Limitations | Independent review used public GitHub API reads and local simulated publication. Hosted recovery success was outside this review |

## Reviewed revisions

| Path | SHA-256 |
| --- | --- |
| Recovery worktree `.github/workflows/recover-v1.0.11.yml` | `837d28e3257e57585bcbb4d5259607ad1c9ceefe37e8dbc6eaa60840dcf0d823` |
| Main worktree `.github/workflows/package.yml` | `23035dae2ed1c8819be5af00558792d3b1496734939e3bfcce7fe00a73b6866c` |

Reviewer `/root/release_compatibility` did not author either workflow.
Policy requested gpt-5.6-sol medium. Actual inherited model, reasoning level
and usage are unavailable. Reviewed December 12, 2026.

## Stable recovery

- The annotated `v1.0.11` tag resolves to
  `b80adaa737e44f9d63f09f92d6007b2908df2e63`. The [stable build run](https://github.com/Endeavoury/Ratatoskr/actions/runs/48974036535)
  used the intended tag and exact commit. The workflow's jq checks accepted
  the public job data with 35 jobs. All build jobs succeeded. Only the GitHub
  release job failed, and the registry jobs were skipped.
- Each of the five pinned artifact IDs matched an unexpired release artifact
  from that source run. `actions/download-artifact@v5` accepts exact artifact IDs,
  repository and cross-run token inputs. It keeps these groups separate.
- The trigger is limited to the recovery branch and the job checks repository
  identity. Default permissions are empty, and recovery grants only Actions
  read and Contents write. The workflow verifies the existing tag before
  downloading and uses `--verify-tag` when creating a draft. It contains no
  tag mutation or registry publish operation.
- The publish step validates the installed package filenames, requires nonempty
  asset leaves and rejects duplicate basenames. Nested content is preserved
  for source lookup. Only actual files are passed to GitHub CLI. Draft retry
  skips uploaded same-size assets, replaces starter assets and fails on
  uploaded size mismatches.
- Independent shell fixtures passed first publication, partial draft retry,
  a pre-existing asset size mismatch and duplicate filenames.

## Permanent delivery correction

- The artifact download retains separate group directories. This fixes the
  reviewed collision gap where merged extraction could overwrite a file
  before the duplicate-name check. Recursive NUL-safe collection enumerates
  only leaf files and rejects empty asset sets, invalid filenames and duplicate
  basenames before attempting remote changes.
- The stable creation, preview creation and draft resume routes use the
  same collected asset paths. Shell fixtures passed nested stable and preview
  creation, partial draft resume, identical relative paths in separate groups
  and an empty asset list. Fixture directory names with spaces remained one
  argument per asset.
- The exact stable and preview checks, publish eligibility and binding or
  package code are unchanged by this correction. Workflow lint and
  `git diff --check` passed. Only the unsupported `concurrency.queue`
  diagnostic was excluded for the permanent workflow.

## Disposition

APPROVED for the exact recovery and permanent workflow revisions above.
The orchestrator owns the authorized workflow pushes and hosted verification.
No reviewer remote writes took place.

# Package delivery completion

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | master-package-delivery-completion |
| Workflow ID | master-package-delivery |
| Target | component/github-actions |
| Owner role | protocol-orchestrator/intake |
| Status | COMPLETE |
| Baseline revision | d9852dd666696ebe05990f4488e81cd34b66c187 |

The release workflow runs current CI for each pushed master revision and
publishes a numbered GitHub prerelease after it passes. Stable tags continue
to produce stable releases. The workflow can publish the matching NuGet, npm,
and PyPI distributions once the maintainer configures registry access.
Existing Maven, Rust, Ruby and source bundles remain part of the release.

The binding implementer authored the workflow and release guard changes.
The documentation writer updated the publishing guide. The orchestrator
recorded the independent G12, G13 and G14 reviews in the workflow state.

## Evidence and handoff

- [Local verification](verification.md) covers version routing, workflow lint,
  native tests and package installation.
- [Final acceptance](../../final-reviewer/final-review/reviews/g14.md) records
  the reviewed revisions and remaining operational limits.
- [Publishing guide](../../../../../../docs/publishing.md) gives account and
  environment setup. The first hosted execution and actual registry uploads
  remain unverified. Implementation and review made no remote writes.

Command working directory was the Ratatoskr repository root. The orchestrator
owned the request, manifest, state and its intake workspace. Source changes
and gate findings were written by their separately assigned owners.

The role policy requests gpt-5.6-terra at low effort. The effective inherited
Codex model, effort and token usage were unavailable. Verification resumed
from the durable workspace after a session interruption.

# GitHub Actions repair

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | github-actions-repair-request |
| Workflow ID | github-actions-repair |
| Target | component/github-actions |
| Owner role | protocol-orchestrator |
| Status | APPROVED (G0 scope) |
| Baseline revision | 589fa40e6467268bc2258a0419bf59b492e73a93 |

The user requested that GitHub CI/CD be fixed. Repair the failing Windows
native build and test path and verify the current release artifact pipeline.
The baseline checkout matched origin/master and had no local changes.
The latest native CI run failed in the Windows build and skipped the dependent
NuGet smoke test. Bindings CI passed at the same revision.

Use separately assigned build, test, or binding packaging paths for confirmed
breakage. Existing protocol behavior, public ABI, test expectations, package
versions, and publication policy are authoritative inputs. A GitHub branch run
can validate release artifact assembly without creating a release on a tag or
publishing to PyPI.

Acceptance requires the existing GitHub CI matrix and package smoke test to
pass and release artifact assembly to complete on the candidate. G0 covers
this scope. G7 applies to native verification, G12 to build/packaging
compatibility, and G14 to independent acceptance. Prior protocol design and
vector approvals apply to the existing DNS implementation. No new protocol
requirements, binding capabilities, or product release are requested.

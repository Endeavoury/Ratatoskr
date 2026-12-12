# Stable release final review

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | release-1.0.11-final-review |
| Workflow ID | release-1.0.11 |
| Target | component/release-1.0.11 |
| Owner role | final-reviewer/final-review |
| Status | APPROVED |
| Revision | 1 |
| Source artifacts | Baseline `c1b900a692cc8cf77d82fa274f05d26cd9ab8209` and the [G14 input digest table](reviews/g14.md) |
| Assumptions | The authorized publication uses the repository release workflow. |
| Open questions | Hosted execution and registry enablement are publication checks for the orchestrator. |
| Limitations | Local package artifacts include layout fixtures for five non-host RIDs. This review did not publish anything. |

## Findings

The staged sources match the recorded G12 and final-review inputs. The staged
scope contains the release version, package and workflow metadata, migration
documentation, and the explicitly requested Pages template. The rockspec
rename removes the earlier versioned filename. Unrelated work remains outside
the staged release inputs.

The package files contain `Ratatoskr.DNS` and `Ratatoskr.Core` at 1.0.11.
The DNS package declares a Core dependency at that version. Existing managed
assembly identities are present in both archives. The npm tarball identifies
itself as `@ratatoskr/core` 1.0.11. The native CLI reports 1.0.11 and the
shared library retains SONAME `libratatoskr.so.1`.

The exact workflow version-selection step produces a stable 1.0.11 from
`v1.0.11` and a run-numbered preview from `master`. A stable publication
requires the matching existing tag and completed test and assembly jobs.
The revised preview path distinguishes a missing ref from a transport error
or a conflicting commit. The publishing guide records registry configuration
and the .NET package-reference migration.

## Disposition

Approved for the orchestrator to tag and publish the reviewed candidate.
Hosted release completion and any registry availability need independent
observation after publication.

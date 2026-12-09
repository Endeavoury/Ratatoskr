# Final review of GitHub Actions repair

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | github-actions-repair-final-review |
| Workflow ID | github-actions-repair |
| Target | component/github-actions |
| Owner role | final-reviewer/final-review |
| Status | APPROVED |
| Revision | 1, 2026-12-09 |
| Source artifacts | Workflow request, manifest and state, G7/G12/G13 records, staged candidate, hosted run and commit links below |
| Assumptions | Hosted verification changes are confined to the referenced verification branches. |
| Open questions | No blocking questions. A superseded release run reported a Windows CTest step failure without case-level details. |
| Limitations | Public HTML corroborates hosted results and artifact names. Package content and the Windows installed metadata checks come from G12. |

## Reviewed scope and independence

The approved request covers repairing the existing Windows native and .NET CI paths and assembling the existing release artifacts. Reviewed the staged candidate against baseline `589fa40e6467268bc2258a0419bf59b492e73a93`. All eight changed files match the SHA-256 digests in the G12 compatibility report. All 38 distinct file/revision pairs referenced by workflow state resolved and matched. `git diff --cached --check 589fa40` passed. The source checkout had no unstaged changes to tracked paths.

The native implementer, binding implementers and documentation writer worked in the assignments named in the workflow state. G7, G12 and G13 reviewers are distinct from the artifact authors. Final reviewer `/root/final_review` authored none of the reviewed inputs. G13's note about applicability has been resolved in the orchestrator's current state. Shared state lists no open handoffs or blockers.

## Mandatory checklist

- [x] G0 scope and existing G7, G12 and G13 approvals are current. State retains explicit rationales where other gates do not apply.
- [x] Existing tests, fixtures, public headers and managed FFI declarations are unchanged. The CRT declaration fix preserves the existing RNG call and fallback. The build change keeps the CMake target contract. Existing protocol requirements, design, vectors and binding mappings remain applicable. The repair adds no protocol semantics or composition requirements.
- [x] The diff stays within the assigned source, workflow, package metadata and publishing guide paths. The documentation amendment is the approved package-name update. All production changes fall within the implementation request.
- [x] The published API and ABI contracts are preserved. G12 documents migration for the managed identity and direct MSVC static linking. Existing publication triggers, guards and versions are retained in the candidate.
- [x] Execution evidence and limitations are stated below. No remaining prerequisite or open handoff blocks G14.

## Hosted evidence

- CI run `48401345317` at `9ec375d42fd72c487a1e01cc8862d1cd9d56e129` reports success for all three native/.NET matrix jobs and the dependent NuGet layout smoke job. The CI-specific changes in the staged candidate match that commit apart from the temporary branch trigger. The subsequent Dart metadata and release-only or documentation changes fall outside the CI job inputs. [CI run](https://github.com/Endeavoury/Ratatoskr/actions/runs/48401345317)
- Release run `48402616310` at `b91a1fb715e758d7a0a75029f0da2b7b858876c1` reports six successful native jobs, successful NuGet, Maven, ecosystem and Python assembly, ten artifact entries, and both publication jobs skipped. The candidate uses the same package recipes, architectures, native and managed source, and Dart package inputs. The temporary branch uses a push trigger, fallback version, cancellation, Intel macOS runner and shell diagnostics around the same CTest command. The source candidate retains the original event, version, cancellation, runner and test-shell settings. Publication was outside the verification scope. [Final release run](https://github.com/Endeavoury/Ratatoskr/actions/runs/48402616310)
- The original `macos-latest` runner jobs passed on `48400056257` with the same native source and the prior managed identity. The ecosystem job failed there before the Dart metadata correction. Both explicit macOS target architectures passed on Intel hosts in the final run. The separate bindings workflow passed at the initial native candidate on `48400056242`. [Earlier release run](https://github.com/Endeavoury/Ratatoskr/actions/runs/48400056257) [Bindings CI](https://github.com/Endeavoury/Ratatoskr/actions/runs/48400056242)
- A superseded release attempt reported an unexplained Windows host CTest failure. Both final hosted acceptance runs passed their Windows host tests. G7 also covers independently executed Linux CTest and the hosted Windows native steps. [Superseded release run](https://github.com/Endeavoury/Ratatoskr/actions/runs/48401910580)

## Findings and disposition

G14 **APPROVED** for the staged candidate matching the G12 field digests. The canonical NuGet and managed assembly identity becomes `Endeavoury.Ratatoskr`. The public C# namespace remains `Ratatoskr`, and the legacy `Endeavoury.DNS.Client` package retains its package identity. Consumers referencing the prior canonical package or managed assembly identity must update their references. Direct static linkage in MSVC dual-variant builds now uses `ratatoskr_static.lib`. The exported CMake target and static-only archive name are retained. The orchestrator owns state closure. This approval covers repair and artifact assembly. Tagged GitHub Release and PyPI publication did not run.

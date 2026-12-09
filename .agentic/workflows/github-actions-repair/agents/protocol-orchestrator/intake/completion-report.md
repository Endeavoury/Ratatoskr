# GitHub Actions repair completion

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | github-actions-repair-completion |
| Workflow ID | github-actions-repair |
| Owner role | protocol-orchestrator |
| Baseline | 589fa40e6467268bc2258a0419bf59b492e73a93 |
| Policy model and effort | gpt-5.6-terra low |
| Observed runtime | Codex, effective model and effort unknown |

The repair resolves MSVC's dual-library archive collision, declares the
existing Windows CRT random function, and fixes the Windows DLL search
path. The canonical managed assembly and NuGet package now use
`Endeavoury.Ratatoskr`. The package workflow packs npm from its package
directory and validates Dart with its new package-local license and changelog.
The existing release policy governs publication.

| Verification | Result |
| --- | --- |
| [CI for the repaired code](https://github.com/Endeavoury/Ratatoskr/actions/runs/48401345317) | All jobs passed including the Windows .NET path, sanitizers, and the NuGet smoke test |
| [Bindings CI](https://github.com/Endeavoury/Ratatoskr/actions/runs/48400056242) | All binding jobs passed on the initial native candidate |
| [Release artifact dry run](https://github.com/Endeavoury/Ratatoskr/actions/runs/48402616310) | All six native artifacts and all four package bundles uploaded. GitHub Release and PyPI publication skipped |
| Local validation | Linux Debug and Release CTest, workflow lint, repository version guard, NuGet dependency restore, and Dart dry run passed |

The final release verification used an Intel macOS runner with explicit
x64 and ARM64 build targets. Both original `macos-latest` jobs passed in
[the preliminary run](https://github.com/Endeavoury/Ratatoskr/actions/runs/48400056257).
[One intermediate Windows host test](https://github.com/Endeavoury/Ratatoskr/actions/runs/48401910580/job/148653756084)
failed without a public case-level diagnostic. The subsequent release test
and the final CI Windows tests passed.

The independent gate records and exact input revisions are indexed in
`workflow-state.yaml`. The compatibility review documents the two
consumer-visible naming changes and their migration paths.

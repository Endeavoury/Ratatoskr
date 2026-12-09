# Packaging compatibility review completion

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | github-actions-repair-compatibility-completion |
| Workflow ID | github-actions-repair |
| Target | component/github-actions |
| Owner role | compatibility-reviewer/packaging-compatibility |
| Status | APPROVED |
| Revision | 8, 2026-12-09 |
| Source artifacts | [Compatibility report](compatibility-report.md) and [G12 record](reviews/g12.md), revision 8 |
| Assumptions | Hosted verification-branch workflow changes are temporary |
| Open questions | None |
| Limitations | Windows install metadata was generated locally without the Windows SDK. Conan was reviewed from source. |

**Role** `compatibility-reviewer/packaging-compatibility`

**Status** G12 APPROVED.

**Summary** The only filename migration is the archive used by manually linked static consumers of dual MSVC builds. It becomes `ratatoskr_static.lib`. The Windows DLL and import archive, single-variant Conan outputs, CMake targets, ABI, wire behavior, binding staging and publication conditions are preserved. The npm step now packs from the Node binding directory. Windows .NET CI uses the native absolute directory for the DLL on its job PATH. It also uses the distinct `Endeavoury.Ratatoskr` assembly and package identity. The original managed identity collided with the native filename on Windows. Legacy package identity and managed namespaces are preserved. Dart packaging now includes its required license and a changelog.

**Artifacts created** [Compatibility report](compatibility-report.md), [G12 review](reviews/g12.md), and this completion report.

**Artifacts modified** None.

**Decisions made** No ABI or package version change indicated. Approved G12 on hosted CI and release assembly plus independent artifact checks.

**Open questions** None.

**Blockers** None. Hosted CI run `48401345317` and release run `48402616310` both passed.

**Handoff required** Orchestrator records G12 and routes the candidate to independent final review.

**Recommended next role** Final-reviewer for G14.

**Working directories** Commands ran from `/mnt/development/Codex/Ratatoskr` except the npm pack in an isolated temporary copy of `bindings/node`. Only the three files in `.agentic/workflows/github-actions-repair/agents/compatibility-reviewer/packaging-compatibility/` were written in the repository. No shared sources were edited.

**Validation evidence** Compared source and consumed reports, matched hosted native digests, built and compared Linux dynamic export names/types, generated Windows CMake install metadata, packed an isolated npm structural fixture, checked CI syntax and .NET DLL discovery, verified both generated NuGet manifests and the compatibility-only downstream restore/load on Linux, ran Dart dry-run validation on the final commit, and verified the GitHub run jobs and ten hosted artifact names. Both original `macos-latest` configurations passed in the preliminary run. The final release verification temporarily used Intel runners for both explicit macOS target architectures. Checks and limits are in the compatibility report.

**Model and reasoning** Policy requests `gpt-5.6-sol` medium. The delegation identifies the available Codex equivalent as `gpt-6.2-sol` medium.

**Usage and escalations** One review with evidence refreshed for producer corrections. No escalation. Runtime token and spend measurements are unknown.

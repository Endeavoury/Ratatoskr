# Release 1.0.11 documentation report

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | release-1.0.11-documentation-report |
| Workflow ID | release-1.0.11 |
| Target | component/release-1.0.11 |
| Owner role | documentation-writer/release-docs |
| Status | READY_FOR_REVIEW |
| Revision | 1 |
| Source artifacts | Baseline c1b900a692cc8cf77d82fa274f05d26cd9ab8209, approved request, package project files, release workflow, and release version validator |
| Assumptions | Registry operators configure trusted publishing for both new NuGet IDs. |
| Open questions | None for the documentation. |
| Limitations | Local rendering and metadata verification. Hosted deployment and registry publication are release tasks. |

## Coverage

- The root README and .NET guide direct new consumers to `Ratatoskr.Core` and
  applications using `DNS.Client` to `Ratatoskr.DNS`.
- The migration guide maps the old NuGet IDs to the new IDs and identifies the
  managed namespaces, assemblies, and compatibility package dependency.
- The publishing guide explains creation permissions for both new NuGet IDs,
  the existing publishing environments and npm package, and the 1.0.11 preview
  and stable package versions.
- The Pages catalog, manual page, Conan and Maven examples, and Dart and root
  changelogs carry the corresponding package identities or versions.

## Verification

- Ran `python tools/validate_release.py 1.0.11`. All 13 committed product
  version sources agree.
- Compared documented IDs, managed assembly names, registry environment settings,
  and publisher inputs with the candidate project files and workflow.
- Built the documentation in the official GitHub Pages Jekyll container without
  network access. The existing project-relative heading and link check passed
  across all 35 pages. Both new NuGet IDs appeared in the rendered package catalog,
  migration guide and publishing guide.
- Checked all local links in the changed Markdown, catalog package identities,
  previous changelog entries and scoped Git whitespace.

## Changed document revisions

| Path | SHA-256 |
| --- | --- |
| `CHANGELOG.md` | `b1b2f72df734dcfabb488e0f541f0a13e987d3326525f076c7e8e1229a6f0270` |
| `README.md` | `dd4e74a98d0487617979f807eb8b437062de76635b43854614e4ce9ef2728588` |
| `docs/publishing.md` | `14f6aad0a797b6f3d3e21009e3b06faaebb0a384ae8196aa8b94d23956266150` |
| `docs/migration-dotnet.md` | `10ff7e352c411661a6042e884fdb4757c0435ebaf0a0d8120e2690785244fb1f` |
| `docs/site/_data/packages.yml` | `57b2cbddd7dfac402bb7bb711f4c2c141d5ca54551bafd75dced406610019bb8` |
| `docs/man/ratos.1` | `29fb4395a0e150492ebeeb58621404441b49f0af03ba5b974f5ebb537ed96578` |
| `bindings/dotnet/README.md` | `a73d1dfe3e29681bfd902731bb30a30d3a8968a34d358abfcba33194cc068c93` |
| `bindings/c/README.md` | `02c139f4b0b6ed3db747ba7185b184ef45e85ad6a937c6768daf105258973fcc` |
| `bindings/java/README.md` | `3195646b2dd9fc1199d4d9b66069cf5df03b629270973b70287af0f795a01b49` |
| `bindings/dart/CHANGELOG.md` | `f5439e14fa62a1396de13d85c5199f735644a05840366f02055fe7b167d48935` |

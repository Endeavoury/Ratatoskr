# Publishing guide verification

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | master-package-delivery-publishing-guide-report |
| Workflow ID | master-package-delivery |
| Target | component/github-actions |
| Owner role | documentation-writer/publishing-guide |
| Status | READY_FOR_REVIEW |
| Revision | 2 |
| Source artifacts | Baseline d9852dd666696ebe05990f4488e81cd34b66c187. `.github/workflows/package.yml` sha256:cf8e218f387dd9cd55178cebdced2501d2ac569d0d8ac572449db9b59c2577a2. `tools/validate_release.py` sha256:945fb2eedea3af291aa4800600d1312cbf53c8f9c4c4bc92011a9b1a87fa88d0. |
| Assumptions | Maintainer controls the repository and establishes access to each package they enable. |
| Open questions | None for the guide. |
| Limitations | Local documentation validation and public registry metadata. Authenticated publication verification requires registry configuration. |

Guide revision for G13. `docs/publishing.md` sha256:cadca8389109105d7f4d00cd57a11d2942ddfcb7fe2897bef3f0d9b7df64cf59.

| Guide section | Evidence | Audience |
| --- | --- | --- |
| Release triggers and versions | Release metadata and native and binding workflow calls | Package maintainers and consumers |
| Registry enablement | Registry-specific publish jobs and official GitHub, NuGet, npm and PyPI setup documentation | Maintainers |
| Preview install | Package metadata, release filenames and package version outputs | Application developers |
| Stable releases | Committed version guard and existing NuGet compatibility ID version history | Maintainers |
| Release assets | Native matrix, pack and package verification steps, and Maven release profile | Maintainers and package consumers |

Compared the master and tag triggers, CI calls, manual inputs, registry variables,
environments, package IDs, authentication inputs, and Linux wheel tags against the
release YAML. The revised guide describes automatic manylinux tag selection and
the glibc 2.28 build baseline. Repository links resolve and
`git diff --check -- docs/publishing.md` passes.
`python tools/validate_release.py` and `python tools/validate_release.py 0.1.0`
both verified the 13 committed product version sources. A temporary copy of the
13 sources updated to `1.1.0`, including the renamed and updated Lua rockspec,
also passed the validator. Read-only NuGet.org
package metadata reports `Endeavoury.DNS.Client` 1.0.10. Consulted the official
registry configuration guides linked in the publishing guide. GitHub-hosted and
authenticated publication checks remain outside this documentation assignment.
The orchestrator can route the guide and workflow revisions to G13.

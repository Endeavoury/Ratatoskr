# Master package delivery compatibility review

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | master-package-delivery-compatibility |
| Workflow ID | master-package-delivery |
| Target | component/github-actions |
| Owner role | compatibility-reviewer/package-review |
| Status | APPROVED |
| Revision | 1 |
| Source artifacts | Candidate digests in [G12](reviews/g12.md) against d9852dd666696ebe05990f4488e81cd34b66c187 |
| Assumptions | Package owners configure the documented registry identities and environments. |
| Open questions | None blocking local acceptance. |
| Limitations | Local Linux rehearsals used genuine x64 and cross-compiled aarch64 Linux ELF files. Non-Linux binaries were placeholders for layout checks. No hosted Actions run, OIDC exchange, or live publication occurred. |

The change adds a prerelease package channel to the existing stable tag workflow.
Native source, exported ABI, bindings, protocol behavior, public package IDs, and
test expectations match the baseline. Both local workflow calls use the caller's
revision and gate publication. They preserve the independent PR, `main`, and
manual triggers. `master` pushes run those checks through the release workflow.

Preview NuGet, npm and Maven artifacts share the committed base version plus
`-ci.RUN_NUMBER`. Python uses the equivalent `.devRUN_NUMBER`. Stable tags and
manual artifact runs use the committed numeric version. npm chooses `next` for
previews and `latest` for stable releases. The existing `Endeavoury.DNS.Client`
stable package at 1.0.10 requires a higher product version for an ordinary stable
upgrade. The guide documents this ordering, the matching compatibility
dependency, and the explicit install versions. The Lua rockspec lookup accepts a
renamed active rockspec on a version bump.

The six existing runtime targets remain in the release build. Linux x64 and
ARM64 build inside their glibc 2.28 containers. The Python step uses `auditwheel`
to select admissible manylinux tags before upload. NuGet checks the packaged
runtime files and the compatibility dependency. npm installs the actual tarball
in a fresh directory, checks its content, and loads the bundled Linux runtime.
GitHub has all release assets before push-triggered registry jobs download their
respective package files. A retry preserves complete GitHub assets and retries
absent or unfinished ones. Registry jobs use the same release bytes on full
reruns. NuGet pushes the canonical package first and tolerates duplicates,
npm checks integrity before accepting an existing version, and PyPI skips
duplicates for partial publication recovery. A newly published older npm version
can move its dist-tag when a previously failed publication is retried after a
newer version. Exact versions remain installable and the guide uses them.

Independent local checks passed for workflow lint (GitHub's documented
`concurrency.queue` key filtered for actionlint 1.7.12), seven metadata scenarios,
GitHub and npm release shell paths with stubbed commands, a simulated 1.1.0
version bump plus missing/duplicate rockspec rejection, native host CTest 7/7,
.NET 15/15 with its native library path, bundled ABI 1 from locally installed NuGet
and npm packages, and eight tests against the installed Python wheel. Auditwheel
confirmed both Linux architectures at manylinux_2_17 in the rehearsal. Twine
checked distribution metadata for six wheels and one source archive.

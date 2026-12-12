# Publishing guide conformance

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | master-package-delivery-guide-conformance |
| Workflow ID | master-package-delivery |
| Target | component/github-actions |
| Owner role | conformance-reviewer/guide-review |
| Status | APPROVED |
| Revision | 1 |
| Source artifacts | Exact input digests are recorded in [G13](reviews/g13.md). |
| Assumptions | Registry owners configure the documented GitHub environments and trusted publishers. |
| Open questions | None for G13. |
| Limitations | This review inspected local workflow behavior and public registry documentation. It did not trigger a hosted run or authenticate to publish a package. |

| Guide area | Independent check | Result |
| --- | --- | --- |
| Automatic releases | Read the push and dispatch triggers, examined reusable native and binding checks, and exercised seven local release metadata cases. | Master prereleases use `X.Y.Z-ci.N` and `X.Y.Z.devN`. Stable tags and manual builds use the validated committed version. The manual PyPI input is restricted to master. |
| Registry setup | Matched each variable, environment, package ID, credential and OIDC permission to its publish job. Read official instructions for GitHub environments and registries. | The guide distinguishes optional registry setup from GitHub Release delivery. The optional npm bootstrap token is documented within its supported period. |
| Install commands | Compared the three explicit-version examples to package metadata and release outputs. | Names and version forms match. The legacy NuGet dependency floor is documented. |
| Stable release update | Ran `python tools/validate_release.py` and `python tools/validate_release.py 0.1.0`. Inspected the dynamic rockspec filename lookup and current rockspec metadata. | Both commands confirmed 13 sources. The stable checklist gives a matching Lua filename, version and source tag. The author's synthetic version bump is recorded in its report. |
| Package assets | Compared the six-runtime matrix, assembly, smoke checks, Linux build container and auditwheel command. | The guide documents the glibc 2.28 build baseline and lets auditwheel select compatible tags. The prior exact tag mismatch is resolved. |
| Links and formatting | Resolved the local workflow and ABI links and ran `git diff --check`. | Checks passed. |

Registry references checked December 12, 2026. [GitHub environments](https://docs.github.com/en/actions/how-tos/deploy/configure-and-manage-deployments/manage-environments) · [NuGet trusted publishing](https://learn.microsoft.com/en-us/nuget/nuget-org/trusted-publishing) · [npm trusted publishing](https://docs.npmjs.com/trusted-publishers/) · [npm access tokens](https://docs.npmjs.com/about-access-tokens/) · [PyPI pending publishers](https://docs.pypi.org/trusted-publishers/creating-a-project-through-oidc/)

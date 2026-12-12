# GitHub Pages delivery

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | github-pages-docs-deploy |
| Workflow ID | github-pages-docs |
| Target | component/github-pages |
| Owner role | binding-implementer/deploy |
| Status | READY_FOR_REVIEW |
| Revision | 1 |
| Source artifacts | [.github/workflows/docs.yml](../../../../../../.github/workflows/docs.yml), SHA-256 `cf9618a5d3f46ff97380184a966550bb57329d4adcdb180b983dc229eac90370` |
| Assumptions | GitHub hosts the project site at the standard repository path. |
| Open questions | None for the workflow configuration. |
| Limitations | Local render evidence only. Hosted workflow and deployment require repository setup and a qualifying event. |

The workflow renders documentation on pull requests targeting `master`, relevant
pushes to `master`, and manual dispatch. The path filters cover the workflow,
implementation documents, site templates, and binding README files.
Only a `master` run uploads the Pages artifact and enters the `github-pages`
deployment environment. The build token has read access to repository contents.
Pages and OIDC write permissions belong to the separate deployment job.

The build runs the site source preparation script, appends the project base path
to the generated Jekyll configuration, and uses the official Jekyll Pages action.
The repository name supplies `/Ratatoskr` in GitHub Actions. This explicit
setting removes the build's reliance on a Pages API call and lets PRs render
before Pages is enabled. The artifact contains the rendered directory, and the
workflow checks that its entry point exists before uploading.

## Verification

- Ran actionlint 1.7.12 against `.github/workflows/docs.yml` and checked whitespace.
- Verified official action tags `jekyll-build-pages@v1`, `upload-pages-artifact@v5`,
  and `deploy-pages@v5`. The build action points to
  `ghcr.io/actions/jekyll-build-pages:v1.0.13`.
  [Build action](https://github.com/actions/jekyll-build-pages)
  [Artifact action](https://github.com/actions/upload-pages-artifact)
  [Deploy action](https://github.com/actions/deploy-pages)
- Ran the official image with network disabled and no credentials against a
  minimal Jekyll fixture. The explicit build configuration rendered a link at
  `/Ratatoskr/protocols/` as expected.
- Confirmed the repository's canonical name, default branch and disabled Pages
  status through the public repository API. The expected site URL returned
  HTTP 404. The maintainer must select **GitHub Actions** in **Settings → Pages**
  before the first deployment.
  [Repository metadata](https://api.github.com/repos/Endeavoury/Ratatoskr)
  [GitHub Pages publishing settings](https://docs.github.com/en/pages/getting-started-with-github-pages/configuring-a-publishing-source-for-your-github-pages-site)

No remote configuration or repository changes were made by the verification.

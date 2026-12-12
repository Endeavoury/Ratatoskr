# Documentation site report

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | github-pages-docs-site-report |
| Workflow ID | github-pages-docs |
| Target | component/github-pages |
| Owner role | documentation-writer/site |
| Status | READY_FOR_REVIEW |
| Revision | 1 |
| Source artifacts | Core architecture, DNS, binding guides and package metadata at baseline d9852dd666696ebe05990f4488e81cd34b66c187, plus the package delivery guide SHA-256 cadca8389109105d7f4d00cd57a11d2942ddfcb7fe2897bef3f0d9b7df64cf59. |
| Assumptions | GitHub Pages project site for Endeavoury/Ratatoskr, with repository branch master. |
| Open questions | None for site review. |
| Limitations | Local image build and HTML checks only. The browser connection had no available browser. A hosted deployment was outside this assignment. |

## Coverage

The home page introduces the shared C core, public ABI and SDK entry points.
The implementation index links to native architecture, ownership and errors,
the protocol catalog, build and publishing guides, and legacy .NET references.

Three independent inventories under `docs/site/_data/` hold one protocol,
14 language bindings and 14 distribution records. The package-to-language
relationship supports multiple packages for a binding and shared packages such
as Conan for C and C++. Package labels describe the delivery mechanism without
asserting registry availability. The historical .NET DNS RFC audit is labeled
separately from the native DNS implementation guide.

Staging renders canonical Markdown and binding guides with their original relative
paths. Only generated copies add frontmatter and link to repository-only files.
The maintainer guide covers adding catalog records, local preview, and Pages
deployment settings.

## Evidence

- Built with the official Jekyll action image v1.0.13 and the `/Ratatoskr` base path.
- Parsed 35 generated HTML pages and checked 397 same-site links, assets, and
  fragments. All pages had one top-level heading, valid navigation destinations,
  and unique anchor IDs. Checked the local HTTP response for the Packages route.
- Added a synthetic protocol, language and package to a generated source copy.
  The links and pages appeared in all three catalogs with the existing templates,
  including links from both languages associated with the synthetic package.
- Checked all catalog IDs against binding guide directories and relationship IDs.
- Bash syntax and `git diff --check` passed. Git ignore checking confirmed the
  package catalog source survives a regular checkout under
  `docs/site/package-catalog/`. The public route is still `/packages/`.
- External worktree activity committed the earlier candidate as 42e9ae1. This
  report records the corrected local site. The documentation writer made no
  commit or remote write.

## Candidate files

| Path | SHA-256 |
| --- | --- |
| `docs/site/README.md` | `d45af4656062a44c8024ca4f43ab76ffb6ae1bab5199be59680b801f17a3d96e` |
| `docs/site/_config.yml` | `0167c10208b6432abecd8c0fe5bcc648af5282584aca472dd3cc358aade84495` |
| `docs/site/_data/languages.yml` | `1f456e183ce3c250337cf4a8dde16a1180533c9add6aa956f5367c15d4c1b3de` |
| `docs/site/_data/navigation.yml` | `659e319007763a282a0d9966bb218b6a5adbb965fabfc96b78a18d42e9ef6cdb` |
| `docs/site/_data/packages.yml` | `f8f4ca590119aff1ddb7f85bbff1b953ff18027a36344275dc3f81907c5c4bbb` |
| `docs/site/_data/protocols.yml` | `f040465fdf6afb2d9e6e553629f53c8204de0ae78af84d6bd57640e04aab70a4` |
| `docs/site/_layouts/article.html` | `841418cda4f0cfcf714cb707bfcc5b174f6f6107d8101d1861bed707eae71604` |
| `docs/site/_layouts/default.html` | `b3b1feb9bdcdfbff00c8047231b1f4e3a173498a8486f89963a4800cdfbbba8d` |
| `docs/site/assets/site.css` | `0431fd8768e0d4c9491cf27b4002177749e5175be1bfcbd0c48112d62fc8c944` |
| `docs/site/implementation/index.html` | `3a30654a2dca38ffbcaf5faff9eb8a84d31ef2d74eb074231ceb58aebc459249` |
| `docs/site/index.html` | `86f0bae6653385db4c8b7c3e8e3d27e43af15bbacf7a378e0b323cf77bb0fc8c` |
| `docs/site/languages/index.html` | `c6d65b4fa1d9e43d2052c3a9451c6922dabf0f98bb20cd6cd63895029fe7e372` |
| `docs/site/package-catalog/index.html` | `0f6c2c96cf032f26919db2a9de0e08430ae5eebb176f367ba7b9f816dec9e89b` |
| `docs/site/prepare.sh` | `e6842d356ff06de5f72931c1e2f02d209d102387a0a52226175f71a13dfdd646` |
| `docs/site/protocols/index.html` | `82224fbe8801b5654e6154ba0b87f4593bffb839c8645fc0b7f9c7fee1ca5faf` |
| `README.md` | `2f40a584da2e8a7d829a64d97fc0ebb8c510fcc4321dce5de778c2504ada903e` |

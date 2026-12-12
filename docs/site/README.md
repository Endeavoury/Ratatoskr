# Documentation site

The GitHub Pages site uses the existing Markdown files under `docs/` and
`bindings/`. The staging script copies them with their original relative
paths and adds the site layout. Edit the source guides in place.

## Update the catalogs

- **Protocol.** Add a Markdown implementation guide under `docs/`. Register
  its protocol in [protocols.yml](_data/protocols.yml) with a unique ID, source
  path, public header if applicable, and guide links. A Markdown file such as
  `docs/dns.md` appears at `/docs/dns.html`.
- **Language.** Add a binding guide at `bindings/<id>/README.md`. Add its ID,
  display name, and summary to [languages.yml](_data/languages.yml). The
  catalog links to the staged guide.
- **Package.** Add an entry to [packages.yml](_data/packages.yml) with its
  ecosystem, exact published or intended identity, delivery channel, and
  associated language IDs. Multiple packages can reference the same language,
  and one package can serve several languages. Use `language_label` to
  distinguish packages that share an ecosystem. Verify availability before
  describing a package as published.

Use plain Markdown in the canonical guides. Link to staged documents with
relative Markdown links and to repository-only files with their GitHub URLs.

## Preview locally

From the repository root, build with the same Jekyll container used by GitHub
Actions. Use an empty source directory for each build.

```sh
mkdir -p build
source_dir=$(mktemp -d build/pages-source.XXXXXX)
bash docs/site/prepare.sh "$source_dir"

docker run --rm --user "$(id -u):$(id -g)" -v "$PWD:/workspace" -w /workspace \
  --entrypoint jekyll ghcr.io/actions/jekyll-build-pages:v1.0.13 \
  build --source "$source_dir" --destination build/pages-preview/Ratatoskr \
  --baseurl /Ratatoskr

python3 -m http.server 8000 --directory build/pages-preview
```

Open [the local preview](http://localhost:8000/Ratatoskr/).

## Deploy on GitHub Pages

In the GitHub repository, select **Settings → Pages → Build and deployment →
Source → GitHub Actions**. The [GitHub Pages workflow](../../.github/workflows/docs.yml)
builds documentation changes on pull requests and deploys qualifying pushes
to `master`. Run the workflow manually on `master` for the first deployment
or to rebuild the site on demand. The project site is
[endeavoury.github.io/Ratatoskr](https://endeavoury.github.io/Ratatoskr/).
[GitHub Pages publishing settings](https://docs.github.com/en/pages/getting-started-with-github-pages/configuring-a-publishing-source-for-your-github-pages-site)

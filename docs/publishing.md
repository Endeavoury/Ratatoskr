# Publishing Ratatoskr

The release workflow runs the native and binding checks against the revision it
packages. A successful push to `master` creates a GitHub prerelease for the pushed
commit. A version tag creates a stable release.
Find the packages on [GitHub Releases](https://github.com/Endeavoury/Ratatoskr/releases)
and on the release workflow's Actions run. [Release workflow](../.github/workflows/package.yml)

| Trigger | GitHub release | NuGet and npm version | PyPI version | npm dist-tag |
| --- | --- | --- | --- | --- |
| Push to `master` | `v0.1.0-ci.42` | `0.1.0-ci.42` | `0.1.0.dev42` | `next` |
| Push `v0.1.0` | `v0.1.0` | `0.1.0` | `0.1.0` | `latest` |

These examples use the committed product version `0.1.0` and Actions run number
`42`. Use **Run workflow** to build Actions artifacts on demand. The optional
`version` input must match the committed version and defaults to it. On `master`,
the manual `publish_pypi` option also publishes that stable Python version through
the configured `pypi` environment.

## Enable registry publishing

In the repository's **Settings → Environments**, create the environments for the
registries you use. For each, allow the `master` branch and, for stable releases,
tags matching `v*`. In **Settings → Secrets and variables → Actions → Variables**,
set the corresponding **repository variable** to `true` after completing the
registry setup below. GitHub Releases and Actions artifacts are available
independently of these variables. [GitHub environment setup](https://docs.github.com/en/actions/how-tos/deploy/configure-and-manage-deployments/manage-environments)

| Registry | Repository variable | Environment | Package |
| --- | --- | --- | --- |
| NuGet.org | `PUBLISH_NUGET` | `nuget` | `Endeavoury.Ratatoskr`, `Endeavoury.DNS.Client` |
| npm | `PUBLISH_NPM` | `npm` | `@ratatoskr/core` |
| PyPI | `PUBLISH_PYPI` | `pypi` | `ratatoskr-sdk` |

Use owner `Endeavoury`, repository `Ratatoskr`, and workflow filename
`package.yml` for all three trusted publisher configurations.

- **NuGet.org.** Create a Trusted Publishing policy for the `nuget` environment.
  Give its owner permission to create `Endeavoury.Ratatoskr` and publish versions
  for both package IDs. The policy owner needs access to the existing
  `Endeavoury.DNS.Client` package. Set `NUGET_USER` to the NuGet.org profile
  username as a repository or `nuget` environment variable. The job exchanges
  its OIDC token for a short-lived push key. [NuGet trusted publishing](https://learn.microsoft.com/en-us/nuget/nuget-org/trusted-publishing)
- **npm.** Use an account with publishing access to the `@ratatoskr` scope. If
  `@ratatoskr/core` is new, download the npm tarball from a successful GitHub
  prerelease, sign in with `npm login`, and publish it with
  `npm publish ./ratatoskr-core-0.1.0-ci.42.tgz --access public --tag next`
  using the actual filename. For the first publish only, the `npm` environment
  secret `NPM_TOKEN` also accepts a short-lived, scope-limited granular token
  with direct publish and bypass-2FA permissions while npm supports them.
  Revoke the token and remove the secret after publishing.
  [npm scoped packages](https://docs.npmjs.com/creating-and-publishing-an-organization-scoped-package/)
  [npm granular tokens](https://docs.npmjs.com/about-access-tokens/)
- **npm Trusted Publisher.** Once the package exists, open its settings, add a
  GitHub Actions Trusted Publisher for the `npm` environment, and allow
  `npm publish`. Run the first OIDC publish within two days of setup.
  [npm trusted publishing](https://docs.npmjs.com/trusted-publishers/)
- **PyPI.** Add a Trusted Publisher for the `pypi` environment. To create a new
  `ratatoskr-sdk` project, use a pending publisher in the account's Publishing
  settings. The first successful upload creates the project. Install
  `ratatoskr-sdk` and import `ratatoskr` in Python.
  [PyPI pending publishers](https://docs.pypi.org/trusted-publishers/creating-a-project-through-oidc/)

After enabling a registry, push to `master` and check its publish job on the run.
Use **Re-run failed jobs** after correcting a failed registry setup to retry the
same version.

## Install a preview

Use the version from the release you want. For the example run above:

```sh
dotnet add package Endeavoury.Ratatoskr --version 0.1.0-ci.42
npm install @ratatoskr/core@0.1.0-ci.42
python -m pip install "ratatoskr-sdk==0.1.0.dev42"
```

For applications using the legacy `DNS.Client` namespace, install
`Endeavoury.DNS.Client` at the same explicit version. Its dependency on
`Endeavoury.Ratatoskr` starts at that version and supplies the native libraries.

## Cut a stable release

Update the changelog, product versions, and package lockfiles together. Rename
the Lua rockspec to `bindings/lua/ratatoskr-X.Y.Z-1.rockspec` and set its package
version to `X.Y.Z-1` and its source tag to `vX.Y.Z`. Run
`python tools/validate_release.py X.Y.Z` and push that tag for the matching commit
on `master`. Keep the ABI version and shared-library major tied to binary
compatibility. To deliver a stable upgrade to existing compatibility package
users, choose a product version above the latest published
`Endeavoury.DNS.Client` version. [ABI policy](abi.md) [NuGet version history](https://www.nuget.org/packages/Endeavoury.DNS.Client#versions-body-tab)

## Release assets

The workflow builds the C core for Linux, macOS, and Windows on x64 and ARM64.
The canonical NuGet, npm, and Java packages bundle these libraries. Linux builds
use glibc 2.28. PyPI gets two manylinux wheels with tags selected by
`auditwheel`, four macOS and Windows wheels, and a native-free source
distribution. CI checks the NuGet package layout and loads the bundled native
library from the npm tarball and Python wheel installed on Linux.

Java and Kotlin Maven assets, the Rust crate, the Ruby gem, and the archive of
other binding sources are available on GitHub. Maven uses the same release
version as NuGet and npm. Rust, Ruby, and the bundled binding sources use
their committed package versions. To publish Java to Maven Central, verify the
`io.github.endeavoury` namespace, configure the `central` token and OpenPGP signing
key, and stage all six libraries under
`bindings/java/src/main/resources/META-INF/native/`. Run the release profile
with the intended stable version.

```sh
mvn -f bindings/java/pom.xml deploy -Prelease -Drevision=0.1.0
```

# Release pipeline implementation

ACTIVE ROLE: binding-implementer

Work from /mnt/development/Codex/Ratatoskr at baseline d9852dd666696ebe05990f4488e81cd34b66c187.
Read the active skill, AGENTS.md, required shared contracts and the
master-package-delivery request and manifest. Existing ABI and binding designs
are approved distribution inputs under the preceding GitHub Actions repair.

Own .github/workflows/package.yml, .github/workflows/ci.yml, and
.github/workflows/bindings.yml for release routing, package assembly and
publishing only. Optionally adjust bindings/node/package.json or package-lock.json
if packaging requires them. Everything else is read-only. Report and record
completion under .agentic/workflows/master-package-delivery/agents/binding-implementer/release-pipeline/.

Use the committed numeric version as baseline, prerelease suffix -ci.RUN_NUMBER
for NuGet/npm/Maven and equivalent .devRUN_NUMBER for Python, and exact vX.Y.Z
for stable tags. Current stable validation stays authoritative. Keep manual
artifact builds and existing explicit PyPI path where safe. Slot reusable CI
and binding workflows into release as gates at the same SHA, avoiding duplicate
push jobs on master while preserving branch/PR checks. Package all six native
runtimes. Smoke-test the installed npm tarball and inspect NuGet compatibility
dependency versions and runtime contents. Keep auxiliary Maven/Rust/Ruby and
source assets. Use source version with clear documentation for artifact-only
ecosystems if reversioning is unnecessary. Use unique artifacts and preserve
release traceability on retries. Protect push publication scope and least privilege.

Use OIDC in nuget, npm, and pypi GitHub environments; allow an npm bootstrap
token for an unpublished scoped package if feasible. Configure opt-in via
repo vars (PUBLISH_NUGET, PUBLISH_NPM, PUBLISH_PYPI), NUGET_USER username,
and npm environment NPM_TOKEN only for bootstrap. Keep GitHub release assets
available regardless of registry settings. Use documented workflow concurrency
queueing or otherwise avoid losing queued pushes. Check every publishing path
for safe reruns. Never send a live publish/push command. Coordinate exact
setup details with orchestrator for writer. Return candidate and evidence to
compatibility-reviewer through the orchestrator. No further delegation.

The role policy requests gpt-5.6-terra low. This assignment inherits the
Codex route and effort. Record provider settings and usage as unknown when
not exposed.

PyPI warehouse rejects the existing raw Linux wheel tags. This assignment may
also change bindings/python/tools/build_release_wheels.py if needed to build and
verify manylinux wheel artifacts from compatible Linux release native assets.

Independent review found the baseline stable version guard hardcodes the Lua
rockspec name and CI lints that same name. The assignment also owns
tools/validate_release.py to remove this hardcoded version and verify that
the stable package metadata can be bumped without editing the pipeline.

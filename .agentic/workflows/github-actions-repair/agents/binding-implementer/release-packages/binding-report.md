# Release package assembly report

ACTIVE ROLE: binding-implementer. Input baseline: 589fa40e6467268bc2258a0419bf59b492e73a93; request and delegation in `.agentic/workflows/github-actions-repair/`. Scope: binding jobs of `.github/workflows/package.yml`.

## Finding and correction

From the repository root, the existing `npm pack --prefix bindings/node --pack-destination /tmp/ratos-package-check` failed with ENOENT on the root `package.json`. Run npm pack from `bindings/node`, retaining the absolute artifact destination using `GITHUB_WORKSPACE`. A temporary copy with six staged native paths produced a tarball containing all six paths. Files in non-Linux paths were stand-ins, not platform binaries.

## Verification

- Built the native Linux library with CMake in `/tmp/ratos-package-build`.
- Staged that library under all six expected paths as a structural fixture. With Python build/setuptools/wheel installed in a temporary venv, `build_release_wheels.py` produced six named wheels and one sdist; its internal wheel content checks passed. Installed the Linux wheel into a separate clean venv and ran `RATATOSKR_TEST_NATIVE=1 python -m unittest discover -s bindings/python/tests -v`: 8 passed, no system-library override.
- Inspected Maven stage mappings, POM output configuration, NuGet download layout and ecosystem commands. Maven, .NET, Rust, Ruby and Dart toolchains are unavailable locally; their execution and actual cross-platform binaries require the GitHub workflow run. No claim is made that their builds pass.
- No publication or push performed. Native and publication jobs remain outside scope. One correction attempted.

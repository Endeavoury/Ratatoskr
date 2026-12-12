# Stable release verification

The candidate bumps the product version to 1.0.11. The native ABI, library
SONAME and managed assembly names are unchanged. NuGet package identities
become Ratatoskr.Core and Ratatoskr.DNS. npm stays @ratatoskr/core.

- Release guard validated 13 version sources, and the CLI reported 1.0.11.
- Native CTest passed 7/7 both on the host and inside the manylinux image.
  Baseline and candidate exported the same 67 ABI symbols.
- .NET compatibility tests passed 15/15. The workflow packed the named
  NuGet packages and verified all six asset paths. The local layout used
  the genuine Linux x64 build and fixtures for the other five platforms.
  A consumer restored Ratatoskr.DNS from a local feed, resolved Ratatoskr.Core
  and loaded its bundled native ABI.
- Python tests passed 8/8. npm package build and installed ABI smoke passed.
  Java and Kotlin release builds passed in the packaging assignment.
- The previous hosted preview jobs falsely detected missing tags as
  collisions. [The failing job](https://github.com/Endeavoury/Ratatoskr/actions/runs/48957803001/job/150580333677)
  reported that a nonexistent tag belonged to a different commit. The REST
  endpoint returned an HTTP 422 error body. The new exact Git reference lookup
  treats exit 2 as absence and fails closed on other lookup errors. Seven
  simulated release routes passed, and real public Git lookup distinguished
  an existing stable tag from the missing preview tag.
- The 35-page docs build passed project-relative links and includes both
  release package names. The staged catalog template closes the prior
  documentation-build input dependency.
- actionlint passed with its known diagnostic for GitHub's documented
  concurrency.queue property excluded. Whitespace validation passed.

At candidate review, hosted v1.0.11 assembly and registry publishing were
pending. The public GitHub environment list contained only github-pages.
No npm login is available in this checkout. GitHub publishing on push and
the trusted registry configuration are tracked separately.

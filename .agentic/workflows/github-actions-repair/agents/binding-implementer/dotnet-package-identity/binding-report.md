# .NET package identity report

ACTIVE ROLE: binding-implementer. Input baseline 589fa40e6467268bc2258a0419bf59b492e73a93; assignment `agents/protocol-orchestrator/intake/delegations/dotnet-package-identity.md`. Hosted job 148649053401 reported `EntryPointNotFoundException` for `ratos_abi_version` despite native absolute PATH; assignment identifies managed/native `Ratatoskr.dll` filename collision.

Set canonical project PackageId and AssemblyName to `Endeavoury.Ratatoskr` and RootNamespace to `Ratatoskr`. Retained native filename and legacy project's `DNS.Client` assembly. Removed explicit Bash shell from .NET test step so it uses the runner default; retained Windows native PATH setup.

Validation: actionlint passed on ci.yml. Downloaded .NET SDK 8.0.428 to /tmp and packed both projects from a clean temporary git-archive copy containing the candidate project change. Canonical nupkg contained `lib/net8.0/Endeavoury.Ratatoskr.dll` and package ID `Endeavoury.Ratatoskr`; compatibility nupkg contained `lib/net8.0/DNS.Client.dll` and nuspec dependency `Endeavoury.Ratatoskr` version 0.1.0. Initial in-place pack failed due to permission denied on pre-existing obj; temporary copy succeeded. Windows runtime and actual staged native package require hosted verification. No push or publication.

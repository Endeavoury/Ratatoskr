# Disambiguate managed assembly and package identity

ACTIVE ROLE: binding-implementer

Workflow github-actions-repair, assignment dotnet-package-identity. Read
AGENTS.md and the skill and contracts named in the release-packages packet.
The writer owns only bindings/dotnet/src/Ratatoskr/Ratatoskr.csproj and
.github/workflows/ci.yml, plus its reports under
.agentic/workflows/github-actions-repair/agents/binding-implementer/dotnet-package-identity/.
All other files are read-only. Work from /mnt/development/Codex/Ratatoskr.

GitHub job 148649053401 verified the absolute DLL PATH setup and failed
with System.EntryPointNotFoundException for ratos_abi_version. The managed
Ratatoskr.dll collides with native ratatoskr.dll on Windows and during
RID-specific output flattening. Give the managed project the explicit
assembly and NuGet package identity Endeavoury.Ratatoskr, preserving the
Ratatoskr namespace and native filename. The public NuGet Ratatoskr ID
belongs to another project (Saithis); Endeavoury.Ratatoskr had no public
versions in the NuGet API when checked. Preserve the DNS.Client legacy
assembly ID and confirm its package references the corrected project ID.
Keep the native absolute Windows PATH setup and make dotnet test run in
the platform's default shell, as on the verification branch.

Report the change early to start the GitHub run. Independently validate
the assembled managed package identity when possible. Hand off to the
orchestrator and reviewer. Do not push or publish. Same fallback Codex
model/effort as release-packages as recorded there. No further delegation.

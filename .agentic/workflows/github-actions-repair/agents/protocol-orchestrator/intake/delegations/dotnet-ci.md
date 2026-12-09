# Windows .NET CI repair

ACTIVE ROLE: binding-implementer

Workflow github-actions-repair, assignment dotnet-ci. Apply the same role
skill, contracts, baseline, command directory and model policy as the
release-packages delegation. The owner writes only .github/workflows/ci.yml
for .NET test setup and .agentic/workflows/github-actions-repair/agents/binding-implementer/dotnet-ci/
for validation and completion reports. The existing native and .NET test
suite, code, and other workflows are read-only.

GitHub run 48400056543 job 148646965264 passed Windows native build and
CLI tests and failed the C# test step. The workflow currently appends Git
Bash's POSIX-format PWD to the runner path, which is consumed by Windows
processes that need the native DLL under build/Release. Verify and correct
Windows DLL discovery with a native absolute path. Preserve the existing
managed tests and Unix dynamic library discovery. Check actionlint and
report any diagnostic blocker promptly. Hand the candidate to the
orchestrator for the next GitHub run. Do not push. No further delegation.

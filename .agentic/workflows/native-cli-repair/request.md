# Native test and CLI repair

| Field | Value |
| --- | --- |
| Workflow | native-cli-repair |
| Owner | protocol-orchestrator/intake |
| Revision | 525512ecea2226bf729337ee04b2ea9e54fd245f |
| Status | G0 approved |
| Authorization | Maintainer request to repair the project and unit tests and enable the Unix Bash `ratos dns` command |
| Evidence | The old development cache used a prior mount path. Release disabled C assertions. The staged CLI failed to load `libratatoskr.so.1`. |

Restore the local CMake configuration, run the native tests with their existing assertions, and make the installed command work from a writable prefix. Scope covers the test harness and its registration, the CLI target's installation linkage, and the README installation commands. Install to the current user's `~/.local` prefix. All protocol and ABI behavior comes from the existing DNS implementation.

G7 covers the test harness, G12 covers CLI installation compatibility, G13 covers install documentation, and G14 covers independent scoped acceptance. Prior protocol design, native code, binding and fuzz checkpoints are outside this maintenance request. Reuse relevant approved DNS evidence by revision.

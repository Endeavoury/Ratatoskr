# Unix Bash installation documentation

| Field | Value |
| --- | --- |
| Artifact | native-cli-repair-documentation |
| Workflow | native-cli-repair |
| Owner | documentation-writer/unix-install |
| Baseline | Git 525512ecea2226bf729337ee04b2ea9e54fd245f |
| Candidate | README.md Git blob 2f2e695fce4b1be7822240b5f2e3d02dd203c6f5 |
| Installation input | cli/CMakeLists.txt Git blob 0765beeb79a3eb535a9d4d1518fb4040d374432c |
| Status | READY_FOR_REVIEW |

The CLI section shows how to install the completed build into `"$HOME/.local"`, add its executable directory to Bash's `PATH`, and query `example.com`. It points to the Bash startup file for persisting the export. The example uses the build destination from the preceding Build section.

On Linux, CMake installed the Release preset build from `build/release` into a temporary user's `.local` prefix. In a fresh Bash process with startup files disabled and loader variables unset, the documented export selected that staged executable and `ratos dns example.com` returned IPv4 answers. The path in the README is `build` because its preceding commands configure directly into that directory. `git diff --check` passed. This verification used Linux and Bash.

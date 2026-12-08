# G13 Bash documentation review

| Field | Value |
| --- | --- |
| Artifact | native-cli-repair-g13 |
| Workflow | native-cli-repair |
| Reviewer | conformance-reviewer/bash-doc-review (Codex /root, independent of README author) |
| Author | documentation-writer/unix-install (Codex /root/unix_docs) |
| Baseline | Git 525512ecea2226bf729337ee04b2ea9e54fd245f |
| Review input | README.md Git blob 2f2e695fce4b1be7822240b5f2e3d02dd203c6f5 |
| Supporting install input | cli/CMakeLists.txt Git blob c5c3e296ef96d2676cb0ee7db2a719f4a0399c7f |
| Status | APPROVED |

The README builds into `build/` before the new Bash example consumes that directory. The reviewer ran the exact three documented commands in a temporary home using Bash without startup files or loader environment overrides. `command -v ratos` selected the temporary install, and `ratos dns example.com` returned IPv4 results. The example uses existing CLI syntax and its PATH explanation matches Bash behavior. The author report is in `agents/documentation-writer/unix-install/documentation-report.md` within the workflow.

Reviewer settings and token usage were unavailable. Execution covered Linux Bash.

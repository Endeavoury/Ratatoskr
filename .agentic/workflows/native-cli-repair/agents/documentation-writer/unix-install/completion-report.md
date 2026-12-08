# Documentation completion

- Role and status are documentation-writer/unix-install and READY_FOR_REVIEW.
- Summary. The README now includes the Unix Bash commands for a user-local install and a DNS query.
- Artifacts created. [Documentation report](documentation-report.md) and this completion report.
- Artifact modified. README.md Git blob 2f2e695fce4b1be7822240b5f2e3d02dd203c6f5.
- Decision. Use the existing CMake install command with a user-local prefix and a Bash PATH export.
- Open questions and blockers. None for the documented Linux and Bash path.
- Handoff. The orchestrator can route the README candidate and [verification evidence](documentation-report.md) to the independent conformance reviewer for G13.

Commands ran from `/mnt/development/Codex/Ratatoskr`. Records are in `.agentic/workflows/native-cli-repair/agents/documentation-writer/unix-install/`. The sole edited shared path was `README.md`.

Requested model and effort were gpt-5.6-luna and low. The inherited runtime's effective model, effort, and usage were unavailable. One attempt completed the assignment.

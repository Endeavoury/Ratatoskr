# Document the Unix Bash installation

ACTIVE ROLE: documentation-writer

Read AGENTS.md, `.hermes/skills/documentation-writer/SKILL.md`, the shared handoff and directory contracts, and the G13 evidence contract. Use the repository root `/mnt/development/Codex/Ratatoskr` for commands and `.agentic/workflows/native-cli-repair/agents/documentation-writer/unix-install/` for reports. Baseline is 525512ecea2226bf729337ee04b2ea9e54fd245f. G0 scope is in the workflow request. The accepted existing CLI syntax is in `README.md`. The installation candidate and Linux verification are in `agents/c-protocol-implementer/unix-install/implementation-report.md` within this workflow. The user-local command is installed, found by Bash and resolves example.com.

You are the sole writer for the minimal Unix local-install example in `README.md`. Reuse the already documented build steps, show installing to `"$HOME/.local"`, making `"$HOME/.local/bin"` available in Bash if needed, and running an actual `ratos dns` example. No second installer script, shell configuration edits, or broader documentation changes. Preserve existing build and CLI examples. Verify syntax against the working installation. Write `documentation-report.md` and `completion-report.md` in your workspace and hand off to the orchestrator and independent reviewer. Stop with a handoff if evidence contradicts the commands. No further delegation.

Requested model and effort are gpt-5.6-luna / low per MODEL_POLICY.md. Effective inherited Codex model/effort are unknown. No user cap was supplied. Allow one evidence-driven correction.

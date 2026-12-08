# Repair Unix CLI installation

| Field | Value |
| --- | --- |
| Artifact | native-cli-repair-install |
| Owner | protocol-orchestrator/intake |
| Status | IN_PROGRESS |
| Revision | 525512ecea2226bf729337ee04b2ea9e54fd245f |
| Target | CLI target build registration |

ACTIVE ROLE: c-protocol-implementer

The explicit shared-source assignment is limited to the installation linkage of the existing executable in `cli/CMakeLists.txt`. This is a scoped native build registration assignment under the directory contract. Use `/mnt/development/Codex/Ratatoskr` for commands and `.agentic/workflows/native-cli-repair/agents/c-protocol-implementer/unix-install/` for the implementation and completion records. Read AGENTS.md, `.hermes/skills/c-protocol-implementer/SKILL.md`, the directory and handoff contracts, and the ABI contract. Prior DNS implementation and gates are indexed in the existing DNS workflow state.

The shared CLI links at build time but the installer strips its build RPATH. From a staged prefix the ELF loader cannot locate the installed shared SDK. Set up Unix install-time library resolution using the configured CMake bin/lib destinations. Preserve the existing Windows and static-only paths. Keep the executable and library layout and all CLI and protocol semantics. Verify execution with a renamed local prefix, no loader path variables, and a real or loopback DNS lookup. Install the CLI locally after verifying. Handoff to the orchestrator and independent reviewer. Only the assigned file and assignment records may be edited.

Requested model and effort are gpt-5.6-terra / medium per MODEL_POLICY.md. Effective inherited Codex runtime and effort are unknown. No user cap was supplied. Allow one evidence-driven correction if the first verification fails.

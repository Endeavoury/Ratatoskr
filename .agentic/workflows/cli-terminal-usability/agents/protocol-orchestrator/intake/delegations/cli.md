# Improve the CLI presentation

ACTIVE ROLE: c-protocol-implementer

The explicit thin-consumer implementation assignment is limited to `cli/main.c` and `cli/commands/dns.c` under the custom shared-CLI path provision in DIRECTORIES.md. The approved native SDK baseline and current package are read-only. Work from `/mnt/development/Codex/Ratatoskr`. Record source revisions and validation under `.agentic/workflows/cli-terminal-usability/agents/c-protocol-implementer/terminal-ui/`. Read AGENTS.md, the native implementation skill, the directory/handoff contracts, and the CLI/ABI behavior docs. No new protocol stages are required for an opt-in CLI result representation.

Implement `ratos help dns`, examples in DNS help, a `--table` output mode with query type, resolver, response RCODE and record section/name/type/TTL/data, and useful option errors with a help pointer. Treat `--table` and `--json` as mutually exclusive. Preserve ordinary stdout and JSON, retain exit codes, and explain DNS response failures on stderr in plain mode. Ensure a name that equals a type can follow an explicit type. Stage and verify the installed command with the existing user-local mechanism. Handoff to the orchestrator and independent reviewer.

Policy requests gpt-5.6-terra / medium. Effective settings and usage are unknown. One evidence-driven correction is available.

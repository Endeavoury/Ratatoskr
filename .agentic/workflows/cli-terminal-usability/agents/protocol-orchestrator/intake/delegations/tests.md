# Verify the CLI terminal improvements

ACTIVE ROLE: protocol-test-engineer

Read AGENTS.md, `.hermes/skills/protocol-test-engineer/SKILL.md`, the shared directory/handoff contracts and the CLI format contract in the workflow request and `delegations/cli.md`. Baseline Git 90d9d10. Command directory is `/mnt/development/Codex/Ratatoskr`. Own only `tests/integration/dns_fixture_test.py` and your reports in `.agentic/workflows/cli-terminal-usability/agents/protocol-test-engineer/cli-output/`. The existing CTest entry and DNS fixtures are your starting point. Add the smallest deterministic checks that catch a CLI display regression: ordinary line output, equivalent JSON UDP-to-TCP expectations preserved, table data/TTL metadata, JSON/table conflict and help discovery. You may add a loopback NXDOMAIN case if practical. Avoid external DNS in repeatable tests. Keep protocol expectations, CLI source, CMake files and shared state read-only.

The table will have a status line containing NOERROR for success and a single header with SECTION, TYPE, TTL, NAME and DATA. Each row represents a result record and keeps the existing data text, decimal TTL, and result order. Conflict returns 2, empty stdout, and stderr mentioning both flags. Root alias `ratos help dns` prints the same stdout as `ratos dns --help`. Ordinary NXDOMAIN exits 5 and prints the response name on stderr. Wait for the CLI candidate if checks fail solely because the feature is not yet implemented. Use an isolated build under `build/`. Return results, pinned hashes, test and completion reports to the orchestrator. No further delegation.

Policy requests gpt-5.6-terra / medium. Effective Codex settings and usage are unknown. One evidence-driven correction is available.

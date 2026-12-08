# G12 CLI behavior compatibility review

| Field | Value |
| --- | --- |
| Artifact | cli-terminal-usability-g12 |
| Workflow | cli-terminal-usability |
| Target | Ratatoskr terminal command |
| Owner | compatibility-reviewer/cli-behavior |
| Status | APPROVED |
| Baseline | Git 90d9d1031bc8092c55d6b0e38a502b88b4db5ec7 |
| Candidate | `cli/main.c` blob `d84837225b4deef991edf5de5aecb5552418c21c`, `cli/commands/dns.c` blob `c89c39308c4c0e0578b85ca61f95b8d0c64fb72d` |
| Source evidence | [Implementation report](../../../c-protocol-implementer/terminal-ui/implementation-report.md) |
| Limitation | Linux execution |
| Open questions | None |

## Gate identity

- G12 applies to compatibility of the DNS command presentation and argument dispatch.
- The CLI author is c-protocol-implementer/terminal-ui. The reviewer is compatibility-reviewer/cli-behavior, Codex agent `/root/native_tests`. The reviewer authored the separate integration harness, which this gate does not review or approve.
- Requested gpt-5.6-sol with medium reasoning. Effective inherited Codex settings and usage were unavailable.
- Commands ran from `/mnt/development/Codex/Ratatoskr`. Independent comparison used local Release binaries in `build/cli-terminal-tests-baseline` and `build/cli-terminal-tests-release` and standalone loopback probes.

## Evidence

| Criterion | Check | Result |
| --- | --- | --- |
| Existing output and error contracts | Compared exact stdout, exit status, and request bytes after the transaction ID for NOERROR, SERVFAIL, NXDOMAIN and REFUSED against the baseline. Each response ran in default, JSON, verbose and JSON with verbose modes. | All 16 cases preserved stdout and statuses. Verbose and JSON stderr matched the baseline. Plain DNS failures now identify the RCODE on stderr as requested. |
| PTR and timeout | Compared default auto-PTR JSON, served by the same controlled local peer. Ran baseline and candidate against a silent loopback UDP socket. | Identical reverse-name bytes and JSON, including `wireName`. Both timeout runs exited 3 with no stdout. |
| Arguments, help and opt-in table | Checked both format-conflict argument orders, a negative timeout, `--version`, and the DNS help alias. Queried the name `txt` with an explicit TXT type, using response data with a space and maximum decimal TTL. | Conflicts returned 2 and mentioned both flags on stderr. The timeout usage error returned 2 with help guidance. Version output matched. Alias output matched direct help. The table preserved the TXT data and TTL `4294967295` under the expected header. |
| ABI, bindings and protocol behavior | Compared source delta and the JSON renderer, native error mapping, and existing type and default selection helpers. | The JSON renderer, native error mapping and type/default helpers are identical to the baseline. The candidate changes only CLI adapter files. |

## Disposition

APPROVED for the pinned candidate. The opt-in table and help alias extend the CLI. Existing supported argument forms and machine-readable output retain their meaning. Plain DNS error diagnostics and more precise usage messages are intentional user-facing changes. The grammar still accepts a single optional type before the name. The prior undocumented handling of successive type tokens is replaced by using the slot after an explicit type as the name. No ABI or binding migration is needed. Handoff to the orchestrator for scoped final acceptance.

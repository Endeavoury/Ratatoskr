# Terminal CLI documentation

| Field | Value |
| --- | --- |
| Artifact | cli-terminal-usability-documentation |
| Workflow | cli-terminal-usability |
| Owner | documentation-writer/cli-usage |
| Status | READY_FOR_REVIEW |
| Baseline | Git 90d9d10 |
| Delegation | [Documentation scope](../../protocol-orchestrator/intake/delegations/docs.md) |
| Limitation | Linux Release CLI with a loopback resolver |

The README adds the help alias and table example beside the existing usage. The DNS guide and man page describe the table's query and record fields and the mutually exclusive table and JSON options. The answer-only statement applies to plain stdout. The DNS guide records the plain-mode response diagnostics on stderr.

| Candidate | SHA-256 |
| --- | --- |
| README.md | 01faec70ed1ad75cb7cdce2a5d036277f1b1112335e1058d42445b887bd56ce8 |
| docs/dns.md | cb3d8ed0d371a860bdff3c037da0af7ef2a76ff10945e9027ac11506f6c0d6f8 |
| docs/man/ratos.1 | 14dc003027e8f3bf9dbbb79b28c26027d3a0d47400fb39350355aa6c061af5b0 |
| CLI input cli/main.c | ee6ee6db8ea36008d2fea5816e18bad909651051329fbb97faa4171f39c1089e |
| CLI input cli/commands/dns.c | a91828d34ee0d2c4a2de2182866174fc7edb2a032395193ba0d09ad1026bb8f5 |

- A clean Release CLI build in `build/cli-terminal-docs` passed the documentation checks. `ratos help dns` matched `ratos dns --help` and displayed the table option and examples.
- A loopback query displayed the query type, resolver, NOERROR response code, and the expected record fields. The same query in plain mode returned only the address line.
- Combining `--table` and `--json` returned exit 2 with empty stdout and both flags mentioned in stderr. A loopback NXDOMAIN returned exit 5 with empty stdout and an NXDOMAIN diagnostic on stderr.
- GNU groff rendered the man page with warnings enabled and showed the expected synopsis, option, and examples. `git diff --check -- README.md docs/dns.md docs/man/ratos.1` passed.

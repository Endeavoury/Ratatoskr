# G14 terminal usability acceptance

| Field | Value |
| --- | --- |
| Template version | 1 |
| Artifact | cli-terminal-usability-g14 |
| Workflow | cli-terminal-usability |
| Target | Ratatoskr terminal command |
| Owner | final-reviewer/local-cli-review |
| Reviewer | Codex /root/acceptance |
| Status | APPROVED |
| Baseline | Git 90d9d1031bc8092c55d6b0e38a502b88b4db5ec7 |
| Limits | Runtime checks ran on Linux. |
| Open questions | None for the accepted scope. |

## Reviewed scope and independence

The reviewer is independent of the CLI, fixture and documentation authors. The tracked diff from the recorded baseline is limited to the following files.

| Candidate | SHA-256 | Author | Review |
| --- | --- | --- | --- |
| `cli/main.c` | `ee6ee6db8ea36008d2fea5816e18bad909651051329fbb97faa4171f39c1089e` | /root | G12 |
| `cli/commands/dns.c` | `eedc542bc8a7854f54869fb704e97d9ecc69e76e5989470b28ded12ab8ae01bb` | /root | G12 |
| `tests/integration/dns_fixture_test.py` | `d407814b9d48ecc58aa3436a1096489b6728d04652cbd22500ebbef35b2c6cb7` | /root/native_tests | G7 |
| `README.md` | `01faec70ed1ad75cb7cdce2a5d036277f1b1112335e1058d42445b887bd56ce8` | /root/unix_docs | G13 |
| `docs/dns.md` | `cb3d8ed0d371a860bdff3c037da0af7ef2a76ff10945e9027ac11506f6c0d6f8` | /root/unix_docs | G13 |
| `docs/man/ratos.1` | `14dc003027e8f3bf9dbbb79b28c26027d3a0d47400fb39350355aa6c061af5b0` | /root/unix_docs | G13 |

The [G7 fixture review](../../protocol-test-engineer/cli-output-review/reviews/g7-cli-output.md), [G12 CLI behavior review](../../compatibility-reviewer/cli-behavior/reviews/g12-cli-behavior.md) and [G13 documentation review](../../conformance-reviewer/cli-doc-review/reviews/g13-cli-docs.md) match their state pins. Each reviewer is independent of the subject under review. The table reads display values through native accessors, and the fixture continues to verify native DNS via local UDP/TCP fallback. The implementation and evidence satisfy the G0 CLI presentation scope. Native behavior, ABI, bindings and shell startup configuration are outside the changed paths.

## Checks and disposition

- All input and output hashes listed in the workflow stages matched the files. The CLI and fixture Git blobs also matched the independent records. `git diff --check` passed.
- `ctest --test-dir build --output-on-failure` passed seven of seven Linux tests. The loopback integration also passed directly against `~/.local/bin/ratos`, checking plain stdout, structured output, section and record rendering, format conflicts, and DNS failure diagnostics.
- Bash located `~/.local/bin/ratos` with loader environment overrides unset. `ratos help dns` matched `ratos dns --help` byte for byte. The installed command returned A records from a live table query and a separate JSON query. The JSON parsed with the expected DNS protocol, query type and record collection.
- There were no open handoffs or blockers in the workflow state. G7, G13 and G12 carry Linux verification. No other platform runtime is claimed.

G14 is approved for the pinned local CLI changes. The protocol-orchestrator may close this workflow.

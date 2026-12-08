# G13 CLI documentation review

| Field | Value |
| --- | --- |
| Artifact | cli-terminal-usability-g13 |
| Workflow | cli-terminal-usability |
| Status | APPROVED |
| Reviewer | Codex /root, conformance-reviewer/cli-doc-review |
| Documentation author | Codex /root/unix_docs, documentation-writer/cli-usage |
| Source baseline | Git 90d9d1031bc8092c55d6b0e38a502b88b4db5ec7 |

The README, DNS guide and man page correctly describe the help alias, table contents, format conflict and stdout semantics. This independent review concerns the documentation only. The reviewer compared installed `ratos help dns` with `ratos dns --help` and ran live A queries in table and plain modes from Bash. The loopback fixture passed using the installed CLI, including mode conflict and plain NXDOMAIN diagnostics. Groff rendered the man page without warnings.

| Reviewed input | SHA-256 |
| --- | --- |
| README.md | 01faec70ed1ad75cb7cdce2a5d036277f1b1112335e1058d42445b887bd56ce8 |
| docs/dns.md | cb3d8ed0d371a860bdff3c037da0af7ef2a76ff10945e9027ac11506f6c0d6f8 |
| docs/man/ratos.1 | 14dc003027e8f3bf9dbbb79b28c26027d3a0d47400fb39350355aa6c061af5b0 |

The installed CLI used main Git blob d84837225b4deef991edf5de5aecb5552418c21c and DNS command Git blob c89c39308c4c0e0578b85ca61f95b8d0c64fb72d. Verification ran on Linux. Effective model and reasoning effort were unavailable.

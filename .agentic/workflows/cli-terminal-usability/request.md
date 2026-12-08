# Ratatoskr terminal usability

| Field | Value |
| --- | --- |
| Workflow | cli-terminal-usability |
| Owner | protocol-orchestrator/intake |
| Status | G0 approved |
| Baseline | Git 90d9d10 |
| Authorization | Improve the terminal experience following the Unix ratos DNS setup |

Interpret the request as improvements to the native `ratos` command, with the working user-local installation as the delivery target. Provide a human-readable `--table` DNS view, help examples, and actionable argument and DNS failure messages. Preserve default answer stdout, JSON stdout and exit status meanings. Do not change protocol behavior, C ABI, bindings or shell configuration.

Assign the CLI adapter files, the existing CLI integration fixture, and existing CLI documentation to separate writers. Use the existing approved native SDK as the input. G7 applies to independent harness review. G12 covers CLI behavior compatibility, G13 covers updated usage and G14 covers local final acceptance. Native specification, parser, fuzz and binding stages are outside this CLI-only request.

# CLI terminal implementation

| Field | Value |
| --- | --- |
| Artifact | cli-terminal-usability-implementation |
| Owner | c-protocol-implementer/terminal-ui |
| Status | READY_FOR_REVIEW |
| Baseline | Git 90d9d1031bc8092c55d6b0e38a502b88b4db5ec7 |
| Candidate | cli/main.c Git blob d84837225b4deef991edf5de5aecb5552418c21c |
| Candidate | cli/commands/dns.c Git blob c89c39308c4c0e0578b85ca61f95b8d0c64fb72d |

The root command routes `ratos help dns` through the same command registry and handler as `ratos dns --help`. DNS examples and invalid argument messages describe usage. A recognized type consumes at most the initial positional slot. Plain DNS failures now identify the response code on stderr.

The opt-in table prints the query type, selected resolver, RCODE and all record sections in result order. It reads names, types, TTLs and display data through native accessors. Default answer stdout, JSON stdout and exit mappings use the existing behavior. An explicit empty resolver string retains native system-resolver selection. Only the CLI adapter files changed in this assignment.

The standalone Linux CLI produced the expected help examples and a readable table from a live A lookup. The focused test coverage and build results are recorded by the independent assignments. Effective model, reasoning effort and usage were unavailable.

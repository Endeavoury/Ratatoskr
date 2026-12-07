# Documentation report

## Status

`READY_FOR_REVIEW` for independent G13 review. Target revision is native DNS candidate
`b310acdedcee93c8545b2180b5713355f6412a7a`.

## Evidence trace

| Documented claim | Evidence |
|---|---|
| Blocking query defaults, resolver selection, UDP/TCP fallback | `include/ratatoskr/dns.h`; `src/protocols/dns/dns_client.c` |
| Externally driven states, events, cancellation, result transfer | `include/ratatoskr/dns.h`; `src/protocols/dns/dns_client.c`; G7 review |
| Borrowed result views and owned context/result/request lifetimes | public context/DNS headers; `src/protocols/dns/dns_client.c`; G8 review |
| Defaults, hard limits, and rejected oversized input | `src/protocols/dns/dns_internal.h`, `dns_client.c`; G7/G8 reviews |
| Deferred fuzz evidence and native-only scope | `native-readiness-001/decisions/g9-deferral.md`; workflow request |

## Checks

- Confirmed public names and fields against `include/ratatoskr/dns.h` and context/error headers.
- Confirmed implementation behavior against pinned `dns_client.c` and `dns_internal.h`.
- Ran `git diff --check`.
- Checked changed paths against the assignment allowlist.
- Computed SHA-256 digests after edits (recorded in completion report).

Final document digests: `docs/dns.md` =
`e2f825a2f8fdea225a0564f477809a3a591a1812c15e89d368ecff7d73a551b8`;
`docs/abi.md` = `fa946c1f108fdac4be1ce6c0e89dfe42c7537a7be142d7a12305ddf29c5f0dac`.

## Limitations and open questions

G9 remains applicable and deferred; no fuzz result is claimed. Windows runtime and CMake/CTest
were not rerun by this documentation assignment. No documentation blocker was found.

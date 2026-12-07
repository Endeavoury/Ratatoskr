# DNS-G12-001 implementation report

Status: READY_FOR_REVIEW. Author: c-protocol-implementer `/root/dns_sync_fix`. Requested Codex `gpt-6.1-terra` / medium; actual model, effort, and usage telemetry not exposed to this agent.

Input: delegation `agents/protocol-orchestrator/native-readiness-001/delegations/c-protocol-implementer-g12-sync-error-remediation-001.md`; candidate HEAD `b310acdedcee93c8545b2180b5713355f6412a7a`, original parser Git blob `2a53896ac7f167823219902acd7acff68f140719`; synchronous compatibility baseline `42b0611efa90e4b62f06d07cca64044ae9f090a7`. The packet records G6 readiness for this precise private correction. Reviewed G4 and G5 closure, original G6 record, G12 finding, and G7/G8 configured-limits review records; those G7/G8 approvals concern their earlier candidate, not this new source revision. Approved G4 preserves synchronous behavior, and analysis DNS-REQ-013, 022 and 023 require correlation and no invalid/partial result. G5 closure identifies approved vector candidate `b7d05411cacfeb07be9f6bfbc36f705efdd002c5`, SHA-256 `6950a88d55db12fc892fd39e72f84219bea6d5a81426ef4b73b4c9923232dcd6`.

## Change and trace

`ratos_dns_parse_response_limited` now resets `error` to `RATOS_ERROR_PROTOCOL` immediately after successful `read_name` and its failure branch. This restores the baseline error on both failure to read QTYPE/QCLASS and echoed-name/type/class mismatch. The direct decode-failure branch retains its exact error, including resource errors. Both validation failures still use the existing cleanup; output is initialized to NULL and no result has yet been allocated. Success subsequently assigns the first `read_records` return before testing `error`. No bounds logic, ownership, ABI, defaults, vectors, or expectations changed.

Exact source diff against the pinned parser:

```diff
@@ -424,6 +424,7 @@
     error = read_name(&reader, &question);
     if (error != RATOS_OK) goto cleanup;
+    error = RATOS_ERROR_PROTOCOL;
     if (read_u16(&reader, &qtype) != RATOS_OK || read_u16(&reader, &qclass) != RATOS_OK) goto cleanup;
```

Resulting parser SHA-256: `296460011befc2cf52fe780e9e2e15a6f4ff186b7f1b9c7056ecace2e6ea2147`; Git blob `9c073e43c182ea9fec6726bc3bd7d4325adc39b2`.

## Checklist and evidence

- G6: exact narrow readiness recorded in the packet; G4/G5 and earlier G7/G8 records consulted. New source needs independent G7/G8.
- Scope: pre-edit parser clean, pinned HEAD/blob match; one-line source diff limited to allowed file, three own assignment records only. Pre-existing unrelated dirty and untracked paths preserved.
- Control flow and cleanup: inspected both validation exits, successful decode, failed decode and final result publication/cleanup against baseline. No added arithmetic, allocation or copying; existing bounds checks and ownership remain unchanged.
- ABI/defaults/upstream truth: private source-only change; no headers, defaults, design, tests or vectors edited.
- `git diff --check -- src/protocols/dns/dns_parser.c`: pass.
- Existing `build/sanitize/CMakeCache.txt`: Debug, `RATOS_ENABLE_SANITIZERS=ON`, points to this worktree. `cmake --build build/sanitize --parallel`: pass. `ctest --test-dir build/sanitize --output-on-failure`: 5/5 passed (`ratos_dns_tests`, `ratos_dns_g7_native_verification_tests`, `ratos_abi_tests`, `ratos_cli_help`, `ratos_dns_udp_tcp_integration`).
- No new dynamic reproduction, payload, tests, fuzzing or external traffic was introduced. Existing suite does not establish dedicated coverage of either affected exit; independent review is required. G9 remains deferred as recorded in the packet.

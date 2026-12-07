# DNS-G12-001 compatibility recheck

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G12-SYNC-ERROR-COMPATIBILITY-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | DNS synchronous error, result ownership, and continuity of public native ABI |
| Owner role | compatibility-reviewer/g12-sync-error-rereview-001 |
| Status | BLOCKED for formal G12, DNS-G12-001 resolved |
| Revision | `b310acdedcee93c8545b2180b5713355f6412a7a` plus parser SHA-256 `296460011befc2cf52fe780e9e2e15a6f4ff186b7f1b9c7056ecace2e6ea2147` |
| Source artifacts | [Initial G12 comparison](../g12-native-compatibility-001/compatibility-report.md), [revision-bound G12 recheck](reviews/g12-sync-error-rereview.md) |
| Assumptions | Workflow baseline `42b0611efa90e4b62f06d07cca64044ae9f090a7` and supported public headers define the comparison. |
| Open questions | See Remaining release requirements. |
| Limitations | GCC 16.2.1 Linux x86-64 Debug build; affected branches confirmed by source review. |

## Correction and synchronous behavior

The assigned parser is the only native-source or build-input difference from the pinned candidate. The one-line change sets `error` to `RATOS_ERROR_PROTOCOL` after successful question-name decoding. An incomplete question type/class or an echoed name/type/class mismatch therefore returns the baseline protocol failure. Output was zeroed before validation, and cleanup releases the question before any result is allocated. A name-decoding error takes its original cleanup path before the new assignment, so resource error propagation is preserved. The successful record-parsing path assigns its own status before result publication. These conclusions follow from the baseline parser, corrected `dns_parser.c:411–450`, and unchanged synchronous propagation in `dns_client.c:130–145`.

The independent G7 and G8 reviewers approved this exact delta and source digest. G7 reproduced the five passing existing sanitizer CTest checks. The precise branches affected by the one-line correction were verified statically. Existing successful synchronous calling behavior was independently rechecked here by an isolated candidate build, its ABI and CLI checks, and the existing IPv4 UDP-to-TCP CLI fixture. The baseline CLI also passed its original fixture when the dynamic loader selected the corrected candidate library. No crafted test input or dedicated failure reproduction was made.

## ABI continuity

`nm -D --defined-only --format=posix` produced the same 64 symbol names and types as the initial candidate. The original 45 ELF symbols include all 37 supported baseline public functions. The correction retains the 16 additive public functions and three private exports identified in the initial G12 report. `readelf -d` again reported SONAME `libratatoskr.so.1`. Existing baseline and candidate layout probes, precompiled against their respective headers, both ran against the corrected library and reported ABI 1, product 0.1.0, and the same public layouts as before. In particular, synchronous query options remain 32 bytes with alignment 8 and field offsets `0, 8, 16, 18, 20, 24, 25` on this platform. The initial comparison of calling declarations, layouts and ownership therefore remains applicable. Its caveat on the two private transport exports with changed signatures relative to the workflow baseline also remains applicable.

## Remaining release requirements

DNS-G12-001 is resolved. The baseline synchronous defaults and successful-result ownership are retained. The candidate still changes synchronous resource admission, the error returned for record-limit rejection, OPT handling, and related CLI error routing. The maintenance decision selects the current resource defaults. Acceptance of the remaining behavior and its release documentation is a separate maintainer/design decision under the existing ABI policy. No public binary major increment is indicated by the correction.

DNS-G13-001 and DNS-G13-002 still require design-owner and maintainer disposition under `DNS-NATIVE-REQUEST-CONTRACT-001`. Public request primitives still lack an end-to-end send/correlation path, and the public deadline field remains unused. G13 must approve exact documentation and native evidence after resolution. Formal G12 remains **BLOCKED** pending completed G13 and acceptance of the remaining synchronous compatibility changes. G9 remains applicable, blocked and deferred. G14 remains blocked.

# Independent native verification

| Metadata | Value |
| --- | --- |
| Artifact ID | github-actions-repair-native-test-report |
| Workflow ID | github-actions-repair |
| Target | component/github-actions |
| Owner | protocol-test-engineer/native-review |
| Status | READY_FOR_REVIEW |
| Revision | Candidate 575720e4c5936722757254571a00e18150cf669f; local source digests below |
| Inputs | request.md; windows-build/implementation-report.md; baseline 589fa40e6467268bc2258a0419bf59b492e73a93; unchanged tests at baseline |
| Limitations | No local Windows toolchain; hosted job step status does not establish whether Python fixture was discovered on Windows. |

## Review and evidence

The candidate's two native files match local files: src/CMakeLists.txt SHA-256 `0f599077abe54815c3ef8f0c55405199dfc42092cca347fd0319c0920aeb80e7`; src/protocols/dns/dns_client.c `c6ac02c5dd193c60e4e76b28b9f93595dda3047546ea465a636a1449e3d2e9ec`. Relative to baseline, the former names the static archive `ratatoskr_static` only for MSVC with shared and static enabled, separating it from the DLL import library `ratatoskr.lib`. The latter defines `_CRT_RAND_S` before system headers on Windows; the existing query-ID logic remains unchanged. No test changes against baseline; no new protocol requirements or vectors are introduced by this repair.

| Requirement | Evidence | Result / limitation |
| --- | --- | --- |
| Native builds and existing checks | Linux GNU 16.2.1, Release; commands below | 7/7 passed, including DNS, G7, configured limits, ABI, CLI help, caller-driven, and UDP/TCP CLI integration |
| Release assertions execute | tests/CMakeLists.txt retains `-UNDEBUG` / `/UNDEBUG`; local generated tests compile flags `-O3 -DNDEBUG -UNDEBUG` | Assertions enabled locally; MSVC directive retained in candidate |
| Windows native build/test | GitHub run [48400056543](https://github.com/Endeavoury/Ratatoskr/actions/runs/48400056543), candidate 575720e | Windows native build and Native and CLI tests steps report success; job later failed at C# to native test. Job API alone doesn't list individual CTest cases. |
| CLI fixture | tests/CMakeLists.txt registers integration fixture when Python3 interpreter is found | Executed and passed locally; Windows discovery not established from step status. |

Commands from repository root: `cmake -S . -B build/github-actions-native-review -DCMAKE_BUILD_TYPE=Release`, `cmake --build build/github-actions-native-review --parallel 4`, `ctest --test-dir build/github-actions-native-review --output-on-failure`. CTest total 0.65 s; all seven passed. Fixture uses existing local test harness; no test or expected values were changed. GitHub API jobs were queried with a cache-busting parameter. Candidate CI workflow contains diagnostic wrappers and an extra branch trigger compared to local baseline workflow; both retain the same build and CTest commands. Hosted run also reports skipped NuGet smoke due to the Windows job failure. Overall CI acceptance is therefore not met; route managed failure to orchestrator. No assertion, ownership or protocol behavior defect found within this scoped diff.

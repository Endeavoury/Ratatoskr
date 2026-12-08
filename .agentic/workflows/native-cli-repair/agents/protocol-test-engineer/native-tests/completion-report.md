# Native test completion

| Field | Value |
| --- | --- |
| Artifact | native-cli-repair-test-completion |
| Workflow | native-cli-repair |
| Target | Native CTest harness |
| Owner role | protocol-test-engineer/native-tests |
| Status | READY_FOR_REVIEW |
| Revision | Test registration SHA-256 b28c60b72c8bcc07125f0f2e476aa4e275e0a49fa953df4ea4b539101fea0e2e |
| Source evidence | [Test report](test-report.md) |
| Limitations | Windows and macOS binaries were unavailable |

- **Role** protocol-test-engineer/native-tests.
- **Summary** Native assertions now execute in Release. The existing Unix configured-limits suite runs as part of CTest.
- **Artifacts created** Workspace README, test report and this completion report.
- **Artifacts modified** `tests/CMakeLists.txt`.
- **Decisions** Keep assertion flags local to the test directory. Register the Unix-only test with a 10-second timeout.
- **Open questions and blockers** None.
- **Handoff** The orchestrator routes the pinned registration and test report to an independent protocol-test-engineer for G7 review.
- **Working directory** `/mnt/development/Codex/Ratatoskr`. The test assignment owns its workspace and `tests/CMakeLists.txt`.
- **Validation** Linux GNU Debug and Release and Clang ASan/UBSan each passed 7/7. Release assertions were confirmed in target flags and symbols.
- **Model and reasoning** Policy requested gpt-5.6-terra with medium reasoning. The inherited Codex runtime exposes no verified effective model or effort in the assignment. One implementation attempt. Usage and spend telemetry unavailable.

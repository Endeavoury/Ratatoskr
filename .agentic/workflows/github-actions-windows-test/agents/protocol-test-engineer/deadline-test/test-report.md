# Deadline test correction

| Metadata | Value |
| --- | --- |
| Artifact ID | github-actions-windows-test-deadline-test-report |
| Workflow ID | github-actions-windows-test |
| Target | component/windows-ctest |
| Owner | protocol-test-engineer/deadline-test |
| Status | READY_FOR_REVIEW |
| Baseline | c3c8469bdebee2f14b22b9e144aac356ad061773 |
| Candidate | tests/dns/dns_caller_driven_tests.c SHA-256 50c1e37a0fd9ff484be8ef67f94f18f5395272f580d1be74409565effbb4da23 |
| Inputs | request.md; deadline-test delegation; hosted run 48404062364 at f2a20dc |
| Limitations | Windows repeat and independent review pending. |

Hosted Windows CTest reproduced a failure of `++count < 100000000UL` in `wait_until`; that count depends on clock-read throughput rather than the elapsed monotonic time. The test removes the counter and its check only. The monotonic clock return check, deadline predicate, test cases and semantic assertions remain unchanged. The existing CTest ten-second timeout bounds a stuck test.

From repository root: `cmake -S . -B build/github-actions-native-review -DCMAKE_BUILD_TYPE=Release -DRATOS_BUILD_TESTS=ON`, `cmake --build build/github-actions-native-review --parallel 4`, `ctest --test-dir build/github-actions-native-review --output-on-failure`: Linux GNU 16.2.1, 7/7 passed, caller-driven test 0.60s. `git diff --check` passed. Windows stress validation is delegated to the orchestrator; the author does not approve their own change.

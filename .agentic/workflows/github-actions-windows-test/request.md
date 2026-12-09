# Windows deadline test reliability

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | github-actions-windows-test-request |
| Workflow ID | github-actions-windows-test |
| Target | component/windows-ctest |
| Owner role | protocol-orchestrator |
| Status | APPROVED (G0 scope) |
| Baseline revision | c3c8469bdebee2f14b22b9e144aac356ad061773 |

This work follows the request to fix GitHub CI/CD. The first default-branch
run after the build and packaging repair exposed the intermittent native
test failure previously seen in an intermediate release dry run.
An isolated repeated Windows run reproduced the failing
`++count < 100000000UL` assertion in `wait_until` of the DNS
caller-driven deadline test.

Scope is the deadline test helper in
`tests/dns/dns_caller_driven_tests.c`. Its iteration limit depends on
clock read throughput. The helper should wait for the real monotonic
deadline, with the existing CTest ten-second timeout bounding the test.
Keep the existing protocol assertions and timeout checks. The runtime
clock and implementation are read-only.

Acceptance requires the existing Linux Release CTest suite, repeated
Windows caller-driven tests, and hosted CI. G7 applies to independent
native test review. G14 applies to scoped acceptance. Existing
`github-actions-repair` package and ABI approvals cover the unchanged
production code and package inputs.

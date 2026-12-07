# Caller-driven DNS implementation report

Status: READY_FOR_REVIEW. Baseline `b310acdedcee93c8545b2180b5713355f6412a7a` plus reviewed parser correction. Approved design SHA-256 `745d725174fbc430b5eb5bbb30557e0d6d6f4538103abef55a0ea47f874551de`; scoped G4 binding and compatibility approvals and G6 packet read. Requested gpt-6.1-terra/medium; actual model, effort, and usage unknown.

DNS-G13-001 / DNS-REQ-017–022: start validates, samples deadline, checks capacity, generates one ID, uses the existing A/IN builder and retains one length-prefixed allocation and effective name. The getter returns a state-specific borrowed view. Fallback retains the allocation; completion, failure, cancellation, detachment and destruction release it and existing slots as appropriate. DNS-G13-002 / DNS-REQ-017/022/024: the platform clock supplies checked monotonic nanoseconds, deadline check and both feeds sample once after validation, expiration reports a terminal transport timeout, and empty input preserves pending stream state. Explicit failure/cancellation remain immediate.

Implementation SHA-256:

- `include/ratatoskr/dns.h`: `db2cdc1112845d3ab4c4a868c6b6ee05de7eda7b2a870d13ec0a70b8e17795ee`
- `src/protocols/dns/dns_client.c`: `afe982c3765288464a09e0275513afef17b9955ca8a6f2c3d8377db363fb059c`
- `src/protocols/dns/dns_internal.h`: `f74a24738f306dc2fe41d4a2d4dde71ec8265541b42a0d942cba7a8226cc25f5`
- `src/protocols/dns/dns_clock.c`: `98d6e40f45d83ea0a57de6e92a3ce4e4a8a1c01a00a99a3cf1df49bacbf8a3e4`
- `src/protocols/dns/CMakeLists.txt`: `ba241d5bd3f3ce407bcd5f40b38fe74259dfa42e396815a5a82f73f4317bacfc`

Parser SHA-256 remains `296460011befc2cf52fe780e9e2e15a6f4ff186b7f1b9c7056ecace2e6ea2147`.

Validation from worktree root: `cmake --build build/sanitize -j 4` passed; `ctest --test-dir build/sanitize --output-on-failure` passed 5/5, including native, ABI, CLI and UDP/TCP integration. Cache has `RATOS_ENABLE_SANITIZERS=ON`. `git diff --check` passed. The initial `cmake --build build -j 4` failed because build is a parent directory, then the existing sanitizer build was used. Clock source statically inspected: POSIX feature macro precedes time declarations, nanosecond range and multiplication checked; Windows minimum target and Windows declarations precede GetTickCount64, multiplication checked. Windows build and runtime were not available. No new tests, fuzzing, external traffic or crafted input were performed. Existing tests do not establish new feature coverage; independent test engineer must validate the pinned design and lifetime, deadline, ABI/export and platform behavior.

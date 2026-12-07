# G6 readiness and native caller-driven DNS implementation

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-CALLER-DRIVEN-QUERY-IMPLEMENTATION-001 |
| Workflow ID | dns-implementation-20260913 |
| Role | c-protocol-implementer/caller-driven-query-implementation-001, Codex /root/dns_product_impl |
| Status | IN_PROGRESS |
| Revision | Git b310acdedcee93c8545b2180b5713355f6412a7a plus exact reviewed parser correction |
| Design SHA-256 | 745d725174fbc430b5eb5bbb30557e0d6d6f4538103abef55a0ea47f874551de |

**Approved scope.** Implement the approved bounded caller-driven DNS design at `.agentic/workflows/dns-implementation-20260913/agents/protocol-api-designer/caller-driven-query-001/api-design.md` exactly. Independent G4 representability and compatibility approvals are recorded at `.agentic/workflows/dns-implementation-20260913/agents/binding-api-designer/caller-driven-query-review-001/reviews/g4-caller-driven-query.md` and `.agentic/workflows/dns-implementation-20260913/agents/compatibility-reviewer/caller-driven-query-abi-design-001/reviews/g4-abi-design.md`. The user requested the completed DNS product. Existing G3/G5 protocol semantics and vectors are retained because this addition exposes the already modelled query wire handoff and deadline. This packet establishes G6 for the exact listed files. Preserve the existing one-line parser correction, SHA-256 `296460011befc2cf52fe780e9e2e15a6f4ff186b7f1b9c7056ecace2e6ea2147`.

**Read first.** `AGENTS.md`, `.hermes/skills/c-protocol-implementer/SKILL.md`, the mandatory shared contracts in that skill, the full approved design and both reviewer records. Work from `/mnt/development/Codex/Ratatoskr-dns-implementation-20260913`. Follow exact semantics for A/IN, UDP and framed TCP views, lifetime, slot/cancellation cleanup, zero and finite deadline, monotonic platform clocks, zero-length feeds and no-result failures. Preserve ABI 1, all existing functions and layouts, blocking behavior, name and resource policy and existing bindings. Reuse the native builder. Static inspect the POSIX and Windows clock implementations for declarations and arithmetic. Include useful public header comments.

**Write allowlist.** `include/ratatoskr/dns.h`, `src/protocols/dns/{dns_client.c,dns_internal.h,dns_clock.c,CMakeLists.txt}`, and `.agentic/workflows/dns-implementation-20260913/agents/c-protocol-implementer/caller-driven-query-implementation-001/{README,implementation-report,completion-report}.md`. All other paths read-only, especially parser, tests, docs and state. No source relocation or dependency changes. Do not retain any network input or perform crafted reproduction, fuzzing, external traffic, commits, pushes or further delegation.

**Acceptance.** Use the existing sanitizer build and CTest suite. Preserve external behavior and compile diagnostics. Report exact implementation file hashes, tests and limitations, and hand off to independent protocol-test-engineer. A later test assignment owns new coverage. Stop if a scope or design issue needs disposition. Codex Terra/medium (gpt-6.1-terra) requested. Record model/usage when exposed.

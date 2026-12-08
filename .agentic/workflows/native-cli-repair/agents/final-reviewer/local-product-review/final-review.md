# G14 native test and Unix CLI acceptance

| Field | Value |
| --- | --- |
| Template version | 1 |
| Artifact | native-cli-repair-g14 |
| Workflow | native-cli-repair |
| Owner | final-reviewer/local-product-review |
| Status | APPROVED |
| Baseline | Git 525512ecea2226bf729337ee04b2ea9e54fd245f |
| Reviewer | Codex /root/acceptance |
| Scope | Native test execution, Unix CLI installation, and Bash usage |
| Assumptions | Local maintenance acceptance under the G0 request |
| Open questions | None for scoped acceptance |
| Limits | Runtime checks ran on Linux. macOS and Windows runtime execution was unavailable. |

## Reviewed scope and independence

The reviewer is independent of all three shared-file authors. The tracked diff from the baseline is limited to the following inputs.

| Candidate | Exact revision | Author | Accepted input |
| --- | --- | --- | --- |
| `tests/CMakeLists.txt` | SHA-256 `b28c60b72c8bcc07125f0f2e476aa4e275e0a49fa953df4ea4b539101fea0e2e` | /root/native_tests | [G7 test registration](../../protocol-test-engineer/harness-review/reviews/g7-test-registration.md) |
| `cli/CMakeLists.txt` | Git blob `c5c3e296ef96d2676cb0ee7db2a719f4a0399c7f` | /root | [G12 CLI installation](../../compatibility-reviewer/cli-install-review/reviews/g12-cli-install.md) |
| `README.md` | Git blob `2f2e695fce4b1be7822240b5f2e3d02dd203c6f5` | /root/unix_docs | [G13 Bash documentation](../../conformance-reviewer/bash-doc-review/reviews/g13-bash-doc.md) |

The independent reviewer for each applicable gate differs from its artifact author. G12 covers the corrected installation revision, including preservation of caller-configured runtime library paths. G13 validated the existing README candidate with that corrected executable. G0, these three reviews, and G14 cover the requested changes. The workflow records the applicability rationale for existing DNS design, security, fuzzing and binding checkpoints. Native behavior, public ABI, test source and expected results are preserved by the scoped diff.

## Checks and disposition

- All reviewed source hashes matched. The unchanged limits suite and native test report matched the G7 evidence hashes. `git diff --check` passed.
- The Linux Release tree ran seven of seven CTest tests, including the existing configured-limits test. Its compile flags placed `-UNDEBUG` after `-DNDEBUG`, and the DNS test binary referenced `__assert_fail`. G7 and the author report record the independent Release run and additional Debug and sanitizer results.
- The installed executable in `~/.local/bin` had a loader-relative path to the sibling library directory. A Bash login shell located the binary with loader overrides unset. DNS help displayed, a real A query returned results, and the UDP/TCP loopback fixture passed against the installed executable.
- The workflow records no unresolved handoff. No merge or release publication forms part of this acceptance.

G14 is approved for the pinned Linux maintenance changes. The protocol-orchestrator may close this workflow.

# Final review of Windows deadline test reliability

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | github-actions-windows-test-final-review |
| Workflow ID | github-actions-windows-test |
| Target | component/windows-ctest |
| Owner role | final-reviewer/final-review |
| Status | IN_PROGRESS |
| Revision | 1, 2026-12-09 |
| Source artifacts | G0 request, manifest, workflow state, independent G7, staged diff, and hosted evidence below |
| Assumptions | Hosted verification changes are confined to the referenced branches. |
| Open questions | Full hosted CI acceptance pending. |
| Limitations | Anonymous GitHub evidence exposes run results and annotations. Detailed successful repetition logs require sign-in. |

## Reviewed scope and independence

The staged diff from `c3c8469bdebee2f14b22b9e144aac356ad061773` changes only `tests/dns/dns_caller_driven_tests.c`. It removes the fixed iteration count and its assertion from `wait_until`. The clock call still checks `RATOS_OK`, the loop waits until the monotonic deadline, and the previous deadline and timeout-event assertions remain intact. `tests/CMakeLists.txt` is unchanged and still gives CTest ten seconds. `git diff --cached --check` passed. Production, ABI, and package source are outside the approved follow-up scope and unchanged from the baseline.

All nine distinct state path/revision pairs resolved and matched. The test file SHA-256 `50c1e37a0fd9ff484be8ef67f94f18f5395272f580d1be74409565effbb4da23` matches G7 and both hosted verification commits. G7 reviewer `/root/deadline_gate` is independent of test author `/root/native_review`. Final reviewer `/root/final_review` authored none of the reviewed inputs. State shows no blockers or open handoffs. Existing protocol, ABI, package and documentation acceptance derives from `github-actions-repair`, with the existing requirements and protocol expectations still covered by the same native test assertions.

## Evidence

- Public failure annotations in `48404062364` identify `++count < 100000000UL` in `dns_caller_driven_tests.c:187`. The independent G7 record and local CTest log establish 7/7 passing Linux Release tests for the corrected helper. [Windows failure reproduction](https://github.com/Endeavoury/Ratatoskr/actions/runs/48404062364)
- The repeat workflow at `ff9f73794c61fa3e30a3ceda22038572e0ffec3c` runs CTest `--repeat until-fail:25` in each of two Windows jobs and propagates CTest's exit code. Public run `48404435875` reports both jobs successful. [Windows repeat run](https://github.com/Endeavoury/Ratatoskr/actions/runs/48404435875)
- Release run `48404435247` at `704991d` passed all six native jobs and four downstream package assembly jobs, listing ten artifacts. GitHub Release and PyPI publication skipped. The verifier's branch trigger, fallback version, cancellation, Intel macOS runner and CTest diagnostic wrapper are absent from the source candidate. Both macOS artifact architectures ran on Intel hosts. [Release verification](https://github.com/Endeavoury/Ratatoskr/actions/runs/48404435247)

## Disposition

Full hosted CI acceptance is pending. Source scope, G0/G7 and the Windows and release verification evidence meet their respective criteria.

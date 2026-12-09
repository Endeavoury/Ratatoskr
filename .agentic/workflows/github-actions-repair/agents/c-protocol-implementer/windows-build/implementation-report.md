# Windows native build implementation report

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | windows-build-implementation |
| Workflow ID | github-actions-repair |
| Target | component/github-actions |
| Owner role | c-protocol-implementer/windows-build |
| Status | READY_FOR_REVIEW |
| Revision | Working tree over 589fa40e6467268bc2258a0419bf59b492e73a93; source SHA-256 below |
| Source artifacts | github-actions-repair/request.md and delegation windows-build.md, working tree; DNS G6 record at baseline 589fa40 |
| Assumptions | Existing DNS behavior and ABI remain authoritative. |
| Open questions | None for implementation; Windows CI must verify the actual toolchain. |
| Limitations | No Windows SDK/CRT or runnable Windows environment locally. |

`dns_client.c` enables `_CRT_RAND_S` before system headers so the existing Windows `rand_s` call is declared. Its query ID algorithm and fallback are unchanged. `src/CMakeLists.txt` changes only the MSVC static archive name when building both library variants: shared DLL and import archive retain `ratatoskr`, while the static archive becomes `ratatoskr_static`. Static-only MSVC and all non-MSVC outputs retain their previous names. No public headers, wire behavior, ownership, or vectors change.

Source SHA-256: `src/CMakeLists.txt` 0f599077abe54815c3ef8f0c55405199dfc42092cca347fd0319c0920aeb80e7; `src/protocols/dns/dns_client.c` c6ac02c5dd193c60e4e76b28b9f93595dda3047546ea465a636a1449e3d2e9ec.

Validation from repository root: `cmake -S . -B build/github-actions-native -DCMAKE_BUILD_TYPE=Debug -DRATOS_BUILD_TESTS=ON`, `cmake --build build/github-actions-native --parallel`, and `ctest --test-dir build/github-actions-native --output-on-failure` succeeded (7/7). `git diff --check` succeeded. Forced clang-cl/Ninja Windows CMake generation with compiler works override and placeholder RC/MT tools produced distinct `ratatoskr.dll`, `ratatoskr.lib` import, and `ratatoskr_static.lib` targets; a separate static-only configuration produced `ratatoskr.lib`. This is generation evidence, not a Windows build. The attempted build failed before reaching DNS because Windows CRT headers (`stdio.h`, `stdlib.h`) are unavailable. Actual Windows compile, linking, execution and package validation remain for CI and independent review.

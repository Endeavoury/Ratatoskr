# Native product version implementation

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | release-1.0.11-native-version |
| Workflow ID | release-1.0.11 |
| Target | component/release-1.0.11 |
| Owner role | c-protocol-implementer |
| Status | READY_FOR_REVIEW |
| Revision | Candidate digests below |
| Source artifacts | Baseline c1b900a692cc8cf77d82fa274f05d26cd9ab8209 and [native assignment](../../protocol-orchestrator/intake/delegations/native-version.md) |
| Assumptions | G0 authorizes release metadata. G6 and G7 are inapplicable to this version-only assignment. |
| Open questions | None |
| Limitations | Local Linux x86-64 build. Hosted release execution is outside the native assignment. |

The CMake project version and the three public product-version macros now
describe 1.0.11. The CLI and native version accessors obtain these values
through the existing runtime path. ABI version remains 1 and the shared
library retains its ABI 1 SONAME.

| Changed file | SHA-256 |
| --- | --- |
| `CMakeLists.txt` | `fb5c806bb71cdcc4d291b2b3ba3510080a2b2a0ccdd19cac0b3f4b77831fc0b1` |
| `include/ratatoskr/version.h` | `421de562ade044cc7a00596a25ad0aee8bf0cd71cf6c374efa059cd07446bf4a` |

| Check | Result |
| --- | --- |
| CMake 4.5.1 and GCC 16.2.1, Debug, `RATOS_BUILD_TESTS=ON` | Build and CTest passed, seven of seven. Includes the native ABI test. |
| `build/release-1.0.11-native/ratos --version` | `ratos 1.0.11` |
| `readelf -d` on candidate | SONAME is `libratatoskr.so.1`. |
| `nm -D --defined-only` compared against separately built baseline | Same 67 exported symbols. |
| `git diff --check -- CMakeLists.txt include/ratatoskr/version.h` | Passed. |

Route to the orchestrator and independent G12 compatibility review.

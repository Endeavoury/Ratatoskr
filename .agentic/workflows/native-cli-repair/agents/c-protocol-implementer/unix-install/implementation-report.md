# Unix CLI installation

| Field | Value |
| --- | --- |
| Artifact | native-cli-repair-install-evidence |
| Workflow | native-cli-repair |
| Owner | c-protocol-implementer/unix-install |
| Baseline | Git 525512ecea2226bf729337ee04b2ea9e54fd245f |
| Status | READY_FOR_REVIEW |

The installed shared CLI uses the relative path from the configured executable directory to the library directory. The loader base is `$ORIGIN` on ELF and `@loader_path` on macOS. An explicitly absolute library destination is recorded directly. Static-only and Windows targets retain their existing installation linkage.

Linux Release installation with the default layout resolved `libratatoskr.so.1` with `LD_LIBRARY_PATH` unset. A shared-only build with `tools/bin` and `runtime/lib` also ran after renaming its entire staged prefix. A static-only Release install ran `ratos dns --help`. The user-local install was found by a new Bash login shell and resolved `example.com`. The existing Python UDP/TCP integration fixture passed with the installed binary. The macOS and Windows runtime paths were not available for execution here.

Candidate Git blob for cli/CMakeLists.txt: `0765beeb79a3eb535a9d4d1518fb4040d374432c`.

Independent review identified that the initial property assignment replaced a configured install RPATH. The revised candidate appends the loader-relative path, preserving existing packager values. The user-local install, the README command sequence in a temporary home, and the UDP/TCP integration fixture passed again. Current candidate Git blob `c5c3e296ef96d2676cb0ee7db2a719f4a0399c7f`.

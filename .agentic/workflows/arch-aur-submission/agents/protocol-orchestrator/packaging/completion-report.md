# Arch User Repository package

This assignment covers the native Arch package under `packaging/arch/`, its
generated-file ignore rules, and the submission instructions in
`docs/publishing.md`. The upstream baseline is the public `v1.0.11` tag at
`b80adaa737e44f9d63f09f92d6007b2908df2e63`. The official Arch package search
and AUR RPC returned zero Ratatoskr results before preparation.

The recipe targets Arch `x86_64` and verifies the stable source archive against
a pinned SHA-256 digest. It preserves makepkg's compiler flags and includes
the static archive because the installed CMake configuration exports a static
SDK target. The build also supplies the shared library, CLI, man page, headers,
and upstream MIT license. The separate AUR recipe uses 0BSD and has its own
REUSE metadata and license symlink.

Source verification, `.SRCINFO` comparison, Bash syntax, and the repository
release-version validator passed. In a clean Arch container, `pkgctl license
check` passed, `makepkg` passed all seven tests, and `namcap` reported no findings
after installation. Both `ratos` and `pkg-config` reported version 1.0.11, and
`pacman -Qkk` verified all 31 installed entries. A first submission was
rehearsed against a local bare Git repository. The resulting `master` contained
the five recipe and licensing files, including the license symlink. The AUR
upload remains a maintainer action.

The repository recommends `gpt-5.6-terra` with low reasoning effort for this
role. The active runtime was Codex GPT-6. Its reasoning setting and token usage
were unavailable.

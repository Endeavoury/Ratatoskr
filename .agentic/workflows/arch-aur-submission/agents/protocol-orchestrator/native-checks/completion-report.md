# Arch package checks without Python

Removed the Python check dependency in `packaging/arch/PKGBUILD` and regenerated
`.SRCINFO`. The recipe disables CMake's optional Python fixture discovery and
continues to run all six native checks. The version remains `1.0.11-1` because
the AUR lookup still returned no published package. The publishing guide reflects
the revised recipe.

`makepkg` passed all six checks and produced metadata listing `glibc` as the
runtime dependency and `cmake` as the build dependency. ELF inspection found
only `libc.so.6` for the shared library and the Ratatoskr shared library plus
`libc.so.6` for the CLI. The package installed and `ratos --version` ran in an
Arch container without Python. Pacman verified all 31 installed entries. The
metadata and release version checks passed.

Codex GPT-6 executed the scoped packaging work. The repository recommends
`gpt-5.6-terra` with low reasoning effort for this role. The active runtime's
reasoning setting and usage were unavailable.

# Ratos package name

Renamed the Arch package and AUR package base to `ratos` at the user's request.
The official Arch index and AUR RPC returned zero results for `ratos`. The
previous package name also had no AUR entry, so the first release stays at
`1.0.11-1`. The recipe uses the same upstream Ratatoskr release archive and the
publishing guide uses `ratos.git` and `yay -S ratos`.

The regenerated `.SRCINFO` matches the recipe. `makepkg` passed all six checks.
Package metadata names `ratos`, its installed license is under
`/usr/share/licenses/ratos`, and it provides `libratatoskr.so=1-64`. In a clean
Arch container without Python, pacman installed and verified all 31 entries
and `ratos --version` reported 1.0.11. The package is ready for its first push.

The first-submission description now reads “Multi-protocol command-line
networking utility and SDK.” Bash syntax and generated `.SRCINFO` were checked
after the metadata edit.

Codex GPT-6 executed the packaging change. The repository recommends
`gpt-5.6-terra` with low reasoning effort for this role. The active runtime's
reasoning setting and usage were unavailable.

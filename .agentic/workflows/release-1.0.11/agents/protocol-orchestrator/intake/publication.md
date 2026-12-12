# Release publication

Git accepted the authorized atomic push of master commit
`b80adaa` and the annotated `v1.0.11` tag.

- [Stable workflow](https://github.com/Endeavoury/Ratatoskr/actions/runs/48974036535)
- [Master preview workflow](https://github.com/Endeavoury/Ratatoskr/actions/runs/48974036477)

Both runs were queued at discovery. Publication verification is in progress.

Both hosted builds finished all package jobs. GitHub release publication failed
in the final release step on the [stable run](https://github.com/Endeavoury/Ratatoskr/actions/runs/48974036535/job/150631918725)
and the [master run](https://github.com/Endeavoury/Ratatoskr/actions/runs/48974036477/job/150631808414).
The stable run retains release artifacts at version 1.0.11. The stable tag
resolves to the intended commit. A recovery workflow on a separate branch
will consume the unchanged tag's artifacts and verify publication.

The standard workflow passed top-level glob entries to the GitHub CLI.
The Maven artifact spans separate Java and Kotlin directory trees, which
GitHub upload preserves beneath their common ancestor. Recovery passes only
files and checks duplicate basenames. The permanent workflow fix will use
the same release asset policy.

[Recovery run](https://github.com/Endeavoury/Ratatoskr/actions/runs/48974760773)
downloaded the original five stable artifact groups. It confirmed the nested
layout and published the files to the existing
[stable GitHub Release](https://github.com/Endeavoury/Ratatoskr/releases/tag/v1.0.11).
The tag remains at b80adaa. Public NuGet.org and npm checks returned 404 for
the requested registry versions.

The permanent release workflow now preserves artifact groups until it verifies
the unique leaf files. Independent review approved the recovery and fix.

Stable GitHub Release v1.0.11 is public and marked latest. The three
downloaded NuGet and npm packages matched GitHub's published SHA-256
digests. Both NuGet archives and the npm tarball hold the expected IDs and
version. Native package layouts include all six runtimes. Installed
Linux consumers loaded the native ABI from those downloaded packages.

Master correction e5153d0 ran
[successfully](https://github.com/Endeavoury/Ratatoskr/actions/runs/48974973603)
and published [v1.0.11-ci.27](https://github.com/Endeavoury/Ratatoskr/releases/tag/v1.0.11-ci.27).
Its NuGet.org and npm jobs skipped after the successful GitHub Release
because registry publication is not enabled. The stable downloadable
release is complete. Public registry uploads require publisher configuration.

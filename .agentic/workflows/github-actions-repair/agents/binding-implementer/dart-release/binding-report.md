# Dart release package report

ACTIVE ROLE: binding-implementer. Input baseline 589fa40e6467268bc2258a0419bf59b492e73a93; assignment `agents/protocol-orchestrator/intake/delegations/dart-release.md`. GitHub run 48400056257 ecosystem job exited 65; other listed release jobs passed per assignment.

Reproduced from a clean git archive fixture using official Dart SDK 3.14.3 from the Dart stable archive. `dart pub get && dart pub publish --dry-run` failed with missing package-root LICENSE and warned about missing CHANGELOG.md. Added package-local LICENSE, byte-identical to root canonical LICENSE (`cmp` passed), and a minimal accurate 0.1.0 changelog. Repeated `dart pub publish --dry-run` in the fixture with both candidate files: exit 0, package includes both files, 0 warnings. Dry-run remains enforced; no workflow or publication policy changes and no package published.

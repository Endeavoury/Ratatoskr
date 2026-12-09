# Dart package validation in the release workflow

ACTIVE ROLE: binding-implementer

Workflow github-actions-repair, assignment dart-release. Read AGENTS.md
and the skill and contracts in the release-packages packet. Work from
/mnt/development/Codex/Ratatoskr. This sequential assignment owns the Dart
release packaging step in .github/workflows/package.yml, Dart package
metadata (only bindings/dart/pubspec.yaml, LICENSE, and CHANGELOG.md if
needed), and reports under
.agentic/workflows/github-actions-repair/agents/binding-implementer/dart-release/.
Other files are read-only.

Run 48400056257 passed all six native builds and NuGet/Maven/Python,
but ecosystem-packages failed with exit 65, the likely Dart pub dry-run
validation code. Obtain an official Dart SDK in temporary storage and
reproduce the release step from a fixture clean tree. Fix demonstrated
package validation blockers while keeping dry-run validation enforced.
Prefer using the canonical license at packaging time if Dart requires a
package-local copy; verify any actual package metadata needs. Provide
diagnostic details and candidate early. Do not push or publish. Same
fallback runtime as the release-packages assignment. No further delegation.

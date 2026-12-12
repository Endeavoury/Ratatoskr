# Release asset path correction

ACTIVE ROLE: binding-implementer

After preparing the recovery branch workflow, work from the main
/mnt/development/Codex/Ratatoskr checkout at b80adaa. Own only
.github/workflows/package.yml and evidence under the recovery assignment.
The download step merges Maven artifacts with nested paths because the source
globs have distinct common roots. The publish step must pass only leaf files
to gh, both on new release creation and existing draft/release recovery. Use
recursive, NUL-safe collection with duplicate basenames guarded or staged
flattening with equivalent checks. Preserve canonical assets, exact tag checks,
registry eligibility, and per-push preview. Test with simulated nested Maven
files and the previous flat cases. No remote writes. Send exact candidate
revision for independent review.

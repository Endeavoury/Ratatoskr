# Independent native DNS compatibility assessment

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G12-NATIVE-COMPATIBILITY-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | Ratatoskr native C ABI |
| Owner | protocol-orchestrator/native-readiness-001 |
| Status | IN_PROGRESS |
| Revision | Candidate Git b310acdedcee93c8545b2180b5713355f6412a7a, baseline Git 42b0611efa90e4b62f06d07cca64044ae9f090a7 |
| Source artifacts | Candidate source/headers, existing G4/G7/G8 evidence, revised docs and G13 evidence |
| Open questions | Backward compatibility and impact of undeveloped request capabilities |
| Limitations | Independent assessment only while G13 remains open and G9 is deferred |

**Role and scope.** Act as independent `compatibility-reviewer`, Codex `/root/dns_compatibility`. Record G12 assessment evidence for the in-scope native branch. The maintainer directed sequential continuation after deferring G9. G13 has unresolved technical findings. Assess compatibility independently so the maintainer has the result, while preserving all pending gate prerequisites. `BLOCKED` or `CHANGES_REQUESTED` can describe the gate disposition. A verified favorable compatibility check is evidence for later approval. This assignment includes no source, ABI, docs or version edits.

**Read first.** `AGENTS.md`, `.hermes/skills/compatibility-reviewer/SKILL.md`, `docs/{architecture,repository-layout,abi,contributing}.md`, and the required shared contracts from the skill including `docs/agentic/{DIRECTORIES,HANDOFFS,ARTIFACTS,MODEL_POLICY,REVIEW_GATES}.md`. Read the workflow state, [maintainer scope decision](../decisions/g9-deferral.md), the [open request contract handoff](../handoffs/native-request-contract.md), G4/G7/G8 records including existing compatibility reviews, and G13 disposition `.agentic/workflows/dns-implementation-20260913/agents/conformance-reviewer/g13-native-doc-rereview-001/reviews/g13-native-dns-rereview.md`. Corrected docs source pins are `docs/dns.md` SHA-256 `f85107b6a1cb9c3687896d598e915cd466b5b252445c2cc51899183cf5edd761` and `docs/abi.md` SHA-256 `01d03ed042b3abe0df81d781246aeee9c50746ad4fc22d2d46a85187aca07188`.

**Working directories.** Run commands in `/mnt/development/Codex/Ratatoskr-dns-implementation-20260913`. Allowed shared-path reads include pinned HEAD and base Git content. You may compile the two local revisions in isolated scratch directories and inspect shared-library symbols and metadata on Linux. Use local build evidence only. Keep generated builds in scratch or the existing ignored build directory. Use no external endpoints, fuzz execution, vulnerability reproduction, source changes, or further delegation.

**Write allowlist.** `.agentic/workflows/dns-implementation-20260913/agents/compatibility-reviewer/g12-native-compatibility-001/README.md`, `.agentic/workflows/dns-implementation-20260913/agents/compatibility-reviewer/g12-native-compatibility-001/compatibility-report.md`, `.agentic/workflows/dns-implementation-20260913/agents/compatibility-reviewer/g12-native-compatibility-001/reviews/g12-native-dns.md`, and `.agentic/workflows/dns-implementation-20260913/agents/compatibility-reviewer/g12-native-compatibility-001/completion-report.md`. Every other repository path is read-only. Report exact scope and platform, ABI symbol and type/layout changes, SONAME/ABI version, synchronous calling behavior, compatibility/migration implications of additive request APIs, limitations and the release effect of DNS-G13-001/002. Separate observed results and open product/design questions. Include recommendations grounded in the existing ABI policy and evidence.

**Acceptance and handoff.** Identify any blocking compatibility issue and exact owner. State any prerequisite blocking formal G12 approval. Return the report and disposition to the orchestrator once the evidence is recorded. One bounded assessment pass. No hard budget supplied. Policy requests Sol/medium. Use Codex `gpt-6.2-sol` / `medium` as equivalent, and record observed settings/usage if available.

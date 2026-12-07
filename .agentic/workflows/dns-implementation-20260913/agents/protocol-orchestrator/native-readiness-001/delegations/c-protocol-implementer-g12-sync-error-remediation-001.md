# Restore synchronous DNS response error propagation

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-G12-SYNC-ERROR-REMEDIATION-001 |
| Workflow ID | dns-implementation-20260913 |
| Owner | protocol-orchestrator/native-readiness-001 |
| Status | IN_PROGRESS |
| Revision | Git b310acdedcee93c8545b2180b5713355f6412a7a, parser blob 2a53896ac7f167823219902acd7acff68f140719 |
| Source | Independent G12 scope and DNS-G12-001 at .agentic/workflows/dns-implementation-20260913/agents/compatibility-reviewer/g12-native-compatibility-001/reviews/g12-native-dns.md |
| Limitations | Narrow private compatibility correction. G9 is deferred. |

**Role, scope and G6 readiness.** The maintainer authorized reviewed internal DNS fixes. This packet records G6 readiness for the single private file `src/protocols/dns/dns_parser.c` at the pinned baseline, for DNS-G12-001. Existing approved G4, analysis and vector semantics require invalid responses to fail with no result. The compatibility baseline returned a protocol error. Restore that policy at the two echoed-question validation exits reached after successful name decoding. Preserve whatever error name decoding returned and the single cleanup path. The correction does not change public ABI, protocol policy, resource defaults or accepted expectations. Prior G7 and G8 apply to their earlier subject; independent scoped re-verification is required here.

**Working directories.** Run commands in `/mnt/development/Codex/Ratatoskr-dns-implementation-20260913`. The writer is `c-protocol-implementer`, Codex `/root/dns_sync_fix`, isolated workspace `.agentic/workflows/dns-implementation-20260913/agents/c-protocol-implementer/g12-sync-error-remediation-001/`. Write only `src/protocols/dns/dns_parser.c` and `.agentic/workflows/dns-implementation-20260913/agents/c-protocol-implementer/g12-sync-error-remediation-001/{README,implementation-report,completion-report}.md`. Everything else is read-only. Independent verification follows this assignment.

**Read first.** `AGENTS.md`, `.hermes/skills/c-protocol-implementer/SKILL.md`, and the required docs from the skill including `docs/agentic/{DIRECTORIES,HANDOFFS,ARTIFACTS,SECURITY_MODEL,MODEL_POLICY,REVIEW_GATES}.md`. Read approved declarations and G4/G5/G7/G8 records as referenced in workflow state, G12 report and baseline Git 42b0611efa90e4b62f06d07cca64044ae9f090a7. Confirm exact old/new source revisions and permitted paths.

**Validation and handoff.** Use source control-flow inspection and the existing sanitizer build/CTest suite. Keep diagnostics local and use existing tests without introducing crafted inputs, new test cases, fuzzing, or replay. Record the source diff and resulting SHA-256, full checklist, and test outcomes. Submit `READY_FOR_REVIEW` to the orchestrator for independent G7 and G8. Stop if evidence requires scope beyond the stated private path. No commits, pushes or further delegation. Dispatch uses Codex `gpt-6.1-terra` / `medium` as the available Terra equivalent. Report settings and usage when exposed.

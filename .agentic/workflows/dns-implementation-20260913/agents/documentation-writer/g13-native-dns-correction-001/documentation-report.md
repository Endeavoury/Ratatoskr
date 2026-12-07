# Correction report

Status: `READY_FOR_REVIEW`.

- DNS-G13-001: made synchronous `ratos_dns_query` the supported end-to-end entry
  point; documented that request send bytes and private correlation ID are not exposed,
  and constrained TC fallback to accepted correlated TC input.
- DNS-G13-002: documented that `deadline_monotonic_ns` is unused/un-enforced and that
  callers must report expiry through `ratos_dns_request_transport_failed`.
- Clarified request-object cancellation versus synchronous in-flight cancellation and
  that capability bits do not establish end-to-end usability.

Evidence: public DNS header, `dns_client.c`, and independent G13 review. `git diff
--check` passed. G9 remains deferred; the underlying G4 discrepancy remains open for
compatibility/design owners.

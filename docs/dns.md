# DNS module

The native DNS API is a unicast stub/client API. It does not provide a recursive
resolver, authoritative server, cache, or encrypted transport.

## Native query APIs

There are two supported end-to-end native APIs: the blocking call and the caller-driven
request path. For blocking use, create a context, initialize `ratos_dns_query_options`, call
`ratos_dns_query`, inspect the result, and destroy both the result and context. A null
`server` uses the first resolver found in platform configuration; defaults are port 53,
5000 ms per transport, type A, and recursion requested. A nonzero result rcode is still
a structured successful result when the function returns `RATOS_OK`.

The caller-driven path is a complete public query product for applications that own
socket/event scheduling. `ratos_dns_request_start` builds one A/IN query;
`ratos_dns_request_get_query` exposes its UDP payload, or the two-byte big-endian
length prefix plus the same payload after TCP fallback. The view is immutable and
borrowed while the request remains pending and its context is live; reacquire it after
fallback. The caller sends UDP and supplies the actual peer endpoint, or opens TCP and
supplies the ordered stream. TCP feeds report exact consumption so the caller retains
any suffix. Partial input emits `RATOS_DNS_EVENT_PENDING`. On completion, take the
owned result with `ratos_dns_request_take_result`; destroy the request afterward.
After a successfully parsed matching UDP response with the truncated (TC) flag, the
request emits `RATOS_DNS_EVENT_NEED_TCP_FALLBACK` only when a TCP connection slot is
admitted. If slot admission fails, it emits `RATOS_DNS_EVENT_TERMINAL_ERROR` with
`RATOS_DNS_ERROR_CLASS_RESOURCE_LIMIT` and returns `RATOS_ERROR_OUT_OF_MEMORY`.
Transport failure and cancellation are explicit terminal operations. Request
cancellation cancels the state object; it is not synchronous in-flight cancellation.
Context destruction cancels pending requests and detaches their handles; callers must
still destroy detached requests.

The request state object accepts IPv4 or IPv6 endpoint facts and is currently prepared
for an A query. `ratos_dns_capabilities()` includes
`RATOS_DNS_CAP_CALLER_DRIVEN_QUERY` when this path is available. The other additive
entry points are `ratos_dns_monotonic_now_ns` (a monotonic nanosecond sample) and
`ratos_dns_request_check_deadline` (an explicit poll); neither installs a background
timer. The caller owns scheduling and socket I/O.

`deadline_monotonic_ns` is an absolute value in the clock domain returned by
`ratos_dns_monotonic_now_ns`. Zero disables library enforcement. A finite deadline
spans UDP and TCP and is not reset by fallback. Call
`ratos_dns_request_check_deadline` from the caller's timer; receive operations also
check it before processing input. Expiry produces a terminal transport timeout with
no TCP bytes consumed. Callers may still use
`ratos_dns_request_transport_failed` for explicit transport failures.

## Supported records

Typed parsing is implemented for A, AAAA, CNAME, MX, TXT, NS, PTR, SOA, SRV, NAPTR,
and CAA. Unknown types retain their numeric type, TTL, owner, section, exact raw RDATA,
and RFC 3597-style display text. The dispatch remains extensible for DS, DNSKEY, RRSIG,
NSEC/NSEC3, HTTPS/SVCB, TLSA, SSHFP, LOC, and other future records.

## Resolver and transport

`server = NULL` reads the platform resolver configuration (the first system resolver
for v1). Explicit server names and IPv4/IPv6 literals use `getaddrinfo`. Default port is
53 and default timeout is 5000 ms per transport. UDP is used first; a response carrying
the truncated flag is retried over RFC 1035 two-byte length-framed TCP. Query IDs and
echoed questions are validated.

## Reverse DNS

PTR input that parses as IPv4 is converted to reversed-octet `in-addr.arpa`. IPv6 is
converted to fully expanded, nibble-reversed `ip6.arpa`. An already constructed reverse
name is also accepted. The CLI auto-selects PTR for input that looks like an IP; the
explicit `ratos dns ptr` form is preferred in scripts.

## CLI output and exits

For example, `ratos dns a example.com --server 1.1.1.1` performs the blocking A query
and prints one address per line on success. Run `ratos help dns` for options and
examples.

Plain output prints one answer RDATA value per line to stdout. DNS response failures
are explained on stderr in plain mode.

Use `ratos dns a example.com --table` to see the query type, resolver, and DNS
response code, followed by records with their section, name, type, TTL, and data.
Choose either `--table` or `--json` for a query.

JSON has stable top-level `protocol`, `query`, and `response` objects. Every record
includes `type`, `typeCode`, `name`, `ttl`, `section`, and typed fields such as
`address`, `exchange`, `strings`, or `target` (unknown types use `data`). Additive JSON
fields may appear in minor versions; existing fields will not silently change meaning.
For reverse lookups, `query.name` is the user's IP input and `query.wireName` contains
the generated `in-addr.arpa` or `ip6.arpa` name.

| Exit | Meaning |
|---:|---|
| 0 | success / NOERROR |
| 1 | general failure |
| 2 | invalid arguments |
| 3 | timeout |
| 4 | network failure |
| 5 | DNS or protocol failure, including nonzero rcode |
| 6 | unsupported operation |
| 7 | permission denied |

## Security and limits

The parser bounds every read. Defaults are 65,535-byte UDP messages and TCP frames,
4,096 total records, 65,535 bytes of expanded names and typed fields, 128 compression
pointer traversals, one outstanding request, and one TCP connection. Zero configuration
values select defaults. `ratos_dns_context_set_dns_limits` rejects zero effective limits,
values above the hard limits, and a connection limit above the outstanding-request
limit. Oversized datagrams/frames and parser exhaustion fail without publishing a
result. Names are limited to 255 wire octets and labels to 63 octets. The parser rejects
cycles, forward/out-of-packet pointers, malformed counts, invalid RDLENGTH, trailing
data, bad IDs, unexpected questions, and invalid reserved header bits.

## Current limitations

- DNSSEC records may be retained raw, but validation is not implemented.
- EDNS, encrypted DNS, mDNS, dynamic update, and AXFR are not in the query ABI.
- v1 uses one native attempt; the legacy .NET adapter supplies its existing resolver
  rotation/retry policy above the native call.
- The synchronous API has one native attempt. The caller-driven state object does not
  perform socket polling, event-loop scheduling, or socket management; callers must
  serialize operations on each context and close their own sockets. It supports the
  A/IN profile only in this release.
- G9 fuzz-campaign evidence is deferred; the limits and sanitizer evidence documented
  here are not a substitute for that pending gate.

# C ABI contract

## Identity and versions

Every public symbol begins with `ratos_`. `RATOS_ABI_VERSION` and
`ratos_abi_version()` report the native ABI generation; product versions come from
`ratos_version_major/minor/patch()`. Public headers are C++ compatible via `extern "C"`.

## Ownership

- `ratos_context_create` returns an owned context; call `ratos_context_destroy`.
- Successful `ratos_dns_query` returns an owned result; call
  `ratos_dns_result_destroy`.
- Records returned by `ratos_dns_result_record` are borrowed from the result.
- Strings and raw bytes returned by accessors are borrowed and immutable. They remain
  valid until the owning context/result is changed or destroyed as documented.
- Callers never pass Ratatoskr memory to the platform C runtime's `free`.
- Destroy functions accept `NULL`.

DNS request handles are owned by the caller after `ratos_dns_request_start`.
`ratos_dns_request_take_result` transfers the owned result to the caller; records and
accessor strings/raw bytes remain borrowed from that result until
`ratos_dns_result_destroy`. A request copies its upstream endpoint. Pending requests
are detached and marked cancelled when their context is destroyed; the request handle
remains the caller's responsibility to destroy. A context must not be mutated or used
for simultaneous operations; separate contexts may be used concurrently.

## Errors

Functions return stable `ratos_error` values. `ratos_error_string` returns a permanent
static description. `ratos_context_error` adds operation detail and remains valid until
the next operation on that context or context destruction. The library does not print.

DNS response rcodes are valid structured responses: `ratos_dns_query` can return
`RATOS_OK` while `ratos_dns_result_rcode` reports NXDOMAIN, SERVFAIL, or REFUSED. This
lets SDK callers inspect authority records and the response code. The CLI maps nonzero
rcodes to exit code 5.

Externally driven DNS requests report pending input, ignored nonmatching UDP input, TCP
fallback, completion, terminal transport/parser/resource errors, and cancellation via
`ratos_dns_event`. Terminal requests do not publish a result unless they reach
`COMPLETE`. `ratos_dns_request_get_query` returns a borrowed immutable UDP payload, or
the length-prefixed form for TCP; the view is invalid after a state transition,
destruction, detachment, or context teardown. Transport timeouts return
`RATOS_ERROR_TIMEOUT`; other transport failures return `RATOS_ERROR_NETWORK`.

`ratos_dns_monotonic_now_ns` supplies an absolute monotonic nanosecond value.
`ratos_dns_request_check_deadline` explicitly polls a pending request and has no
background timer. A zero `deadline_monotonic_ns` disables enforcement. A nonzero value
is checked across UDP and TCP, including fallback, and expiry terminates the request as
a transport timeout before input is consumed. Callers that previously supplied a
finite deadline must now invoke the deadline check/receive path at their timer wake-up;
finite deadlines are no longer merely advisory. The
`RATOS_DNS_CAP_CALLER_DRIVEN_QUERY` bit lets ABI-1 consumers detect this additive
surface, but it cannot make an old shared library load symbols it does not export.
Directly linked callers therefore require a sufficiently new native library. Applications
that must run with mixed ABI-1 library revisions should check the capability and
dynamically resolve the new symbols (or use version-aware loading) before calling them.
Existing blocking callers and zero-deadline request callers remain compatible.

## ABI-safe types

Owned types are opaque. ABI fields use `uint8_t`, `uint16_t`, `uint32_t`, or pointers.
`ratos_dns_type` and `ratos_dns_section` are fixed-width typedefs with named constants,
not compiler-sized enum fields. Query options must be initialized with
`ratos_dns_query_options_init`; `struct_size` protects appended-field evolution.
The event, endpoint, request-options, and limits structures follow the same
initialization and `struct_size` rule; reserved fields must be zero.

## Compatibility policy

Within ABI 1 Ratatoskr may add symbols, constants, record types, and fields appended to
versioned input structs. It will not remove/rename symbols, reorder existing fields,
change ownership, or expose private layouts. A binary-incompatible change increments
the ABI version and shared-library major version.


# Native caller-driven DNS queries

| Metadata | Value |
| --- | --- |
| Template version | 1 |
| Artifact ID | DNS-CALLER-DRIVEN-QUERY-001 |
| Workflow ID | dns-implementation-20260913 |
| Target | Native DNS request API, ABI 1 |
| Owner | protocol-api-designer/caller-driven-query-001 |
| Status | READY_FOR_REVIEW |
| Revision | Candidate SHA-256 in [the completion report](completion-report.md). |
| Assumptions | One UDP-first unicast DNS A/IN question, with TCP only after the existing correlated UDP TC transition. The caller owns the selected endpoint, sockets, and scheduling. |
| Open questions | None within the bounded design. |
| Limitations | Design proposal based on static review. Platform builds and runtime behavior require verification against an implementation. |

## Baselines

- Source at Git `b310acdedcee93c8545b2180b5713355f6412a7a` plus the reviewed local parser correction SHA-256 `296460011befc2cf52fe780e9e2e15a6f4ff186b7f1b9c7056ecace2e6ea2147`. The task originates from findings DNS-G13-001 and DNS-G13-002. [Request handoff](../../protocol-orchestrator/native-readiness-001/handoffs/native-request-contract.md)
- G3 disposition-partition model at `f26745472178649a60f2cb079937d1bbe3f13c0b` and approved analysis at `5615caed0b7ad0a321d6794e71b79c4195e90384`. This addition realizes the caller side of UDP send, same-query fallback, and deadline events already represented by the model. [Approved model](../../protocol-modeler/g3-disposition-partition-001/protocol-model.yaml)
- Existing G4 design refinements for options, fixed output layout, and context lifetime, as present at the source baseline. Keep the final public declarations and the existing owner/counter relationships. [G4 compatibility design](../g4-compatibility-remediation-001/api-design.md), [G8 accounting design](../g8-accounting-design-001/api-design.md)
- The G7 and G8 private-parser correction approvals and the G12 recheck apply to the pinned correction. The G12 report records separate synchronous release work. [G7 approval](../../protocol-test-engineer/g7-sync-error-review-001/reviews/g7-sync-error.md), [G8 approval](../../security-reviewer/g8-sync-error-review-001/reviews/g8-sync-error.md), [G12 recheck](../../compatibility-reviewer/g12-sync-error-rereview-001/compatibility-report.md)

## Proposed declarations

```c
/* Add to the existing DNS capability constants. */
RATOS_DNS_CAP_CALLER_DRIVEN_QUERY = 1ull << 6

RATOS_API ratos_error ratos_dns_request_get_query(
    const ratos_dns_request *request, const uint8_t **out_bytes, size_t *out_length);

RATOS_API ratos_error ratos_dns_monotonic_now_ns(uint64_t *out_now_ns);

RATOS_API ratos_error ratos_dns_request_check_deadline(
    ratos_dns_request *request, ratos_dns_event *event);
```

The capability bit means all three entry points and the start/feed rules below are available. Keep the six existing bits, ABI generation and SONAME. New consumers linking the new entry points require a native library that exports them. Consumers supporting multiple ABI 1 builds can resolve `ratos_dns_capabilities` and check this bit before resolving and using these three entry points. ABI generation alone cannot distinguish the builds.

## DNS-G13-001 Outgoing wire view

`start` applies existing options, endpoint and name validation and existing outstanding-request admission. Preserve the A/IN query profile, RD selection, numeric endpoint copy and configured receive limits. After preflight checks, generate the request's existing correlation ID once. Call `ratos_dns_build_query` with that ID, the validated name, `RATOS_DNS_A` and RD. Take ownership of the builder's effective name for correlation and store one request-owned wire buffer. Allocate exactly payload length plus two bytes, put the unsigned big-endian payload length first, copy the builder payload after it, and release the builder packet. The current question profile bounds the DNS message at 271 bytes and its framed representation at 273 bytes. Bounds are checked before narrowing the length or forming the framed allocation. Fallback uses the same message and ID and requires no outgoing buffer allocation. On any builder, allocation or admission failure, propagate the applicable error, free partial state, retain no slot or context attachment and leave `*out_request=NULL`.

`get_query` requires both output pointers and initializes every supplied output to NULL or zero before other validation. On an attached UDP_PENDING request it returns `RATOS_OK` and the DNS payload only. On an attached TCP_PENDING request it returns `RATOS_OK` and the prefix plus exactly the same payload. For a NULL request, a missing output pointer, or a terminal or detached request it returns `RATOS_ERROR_INVALID_ARGUMENT`. The accessor is read-only and performs no allocation, clock check or I/O.

A successful view is borrowed and immutable. It is valid while the request remains in the same pending state and its context remains live. Partial TCP input, ignored UDP input, and a pending deadline check leave that state's view valid. Reacquire the view after fallback. Completion, failure, cancellation, destruction, and context teardown invalidate it. If a socket API will read the bytes after the caller resumes request operations, complete the write first or copy the bytes into caller-owned storage. The library owns its buffer throughout; no sender acknowledgement is required.

The caller supplies actual peer endpoint facts with an incoming UDP datagram and delivers TCP bytes only from its selected fallback connection. The caller is responsible for matching the local socket/transport to the request. The native reply parser retains its existing correlation and response rules. The wire view allows callers and responders to use the same transaction ID without a separate ID API. This change retains the existing accepted presentation-name validation and matching rules and adds no new DNS name policy.

## DNS-G13-002 Deadline domain and state transitions

`ratos_dns_monotonic_now_ns` returns the current monotonic time as `uint64_t` nanoseconds since an unspecified platform clock origin. It has no context, allocations, mutable library state or I/O to the network. A NULL output yields `RATOS_ERROR_INVALID_ARGUMENT`. Otherwise it writes zero first and returns `RATOS_ERROR_GENERIC` on clock or conversion failure, or `RATOS_OK` with the sampled value. Nanoseconds are the unit. Resolution and suspension behavior follow the platform clock. Implement with `clock_gettime(CLOCK_MONOTONIC)` on POSIX and `GetTickCount64()` converted from milliseconds on Windows. Use checked unsigned arithmetic for conversions and expose the required platform declarations within the clock source. Wall-clock time must never be substituted.

`deadline_monotonic_ns` is an absolute timestamp in that domain. Callers obtain a sample from the helper and use checked addition of their desired relative duration in nanoseconds. Zero, the initializer default, disables library deadline enforcement. This preserves current behavior for zero-initialized clients and lets applications keep their own timer. A nonzero deadline spans UDP and TCP together, with no reset on fallback, and expires when `now >= deadline`. The same clock must be used for all comparisons. No background timer or callback runs. At a local timer wake-up the caller invokes `check_deadline`, and can sample again to reschedule if it woke early. A caller may still report its own timeout using `transport_failed`.

Start initializes `*out_request=NULL` whenever supplied. Validate the existing parameters, name and context limits, then check a nonzero deadline before capacity admission and allocations. An already-expired deadline returns `RATOS_ERROR_TIMEOUT` with no handle, event, or slot. Clock failure returns `RATOS_ERROR_GENERIC` with the same output state. Start samples once at this check. Expiry after that sample is observed by the next valid feed or explicit deadline check. Zero bypasses clock sampling.

`check_deadline` requires a live attached request in UDP_PENDING or TCP_PENDING and an event output. The existing UDP/TCP receive operations and this new operation initialize the supplied event before any validation and initialize supplied TCP consumption to zero. First validate required arguments, including the UDP endpoint and pointer/length combinations, and then require the expected pending state. Invalid arguments return `RATOS_ERROR_INVALID_ARGUMENT` with the initialized NONE/NEW event. A well-formed call on an attached request in an inapplicable state returns that error with NONE and the current request snapshot. Detached requests follow the existing invalid-argument treatment.

For a valid pending call, perform the same deadline check before peer matching, data reads, stream consumption, allocation, or response/result publication. For a finite deadline sample once per operation. An expired deadline returns `RATOS_ERROR_TIMEOUT`, publishes `TERMINAL_ERROR` with state `FAILED`, error class `TRANSPORT` and transport failure `TIMEOUT`, consumes zero TCP bytes, and publishes no result. A clock failure returns `RATOS_ERROR_GENERIC` with event NONE and the current pending state, consumes zero bytes, and leaves the request and its slots intact for retry or cancellation. With no expiry, `check_deadline` returns `RATOS_OK` with a PENDING event. Any accepted response is evaluated against the sample at the beginning of that feed. A subsequent call on a terminal request follows normal invalid-state behavior, and the request accessors retain its terminal status.

After the deadline check, a zero-length UDP feed with valid peer arguments returns `RATOS_OK` with IGNORED_NONMATCHING. A zero-length TCP feed returns `RATOS_OK` with PENDING, zero consumed bytes, and no changes to accumulated prefix or body. Either feed accepts NULL input at length zero. EOF remains an explicit transport-failure notification. Nonempty feed processing, parser outcomes, exact TCP consumption and unconsumed suffix ownership retain the existing contract. Explicit cancellation and explicit transport failure remain immediate caller actions and retain their existing dispositions independent of automatic deadline checks.

## Ownership and cleanup

| State or action | Request-owned outgoing bytes | Request and result lifetime |
| --- | --- | --- |
| Pending after successful start | One framed allocation with a pending-state view | Caller owns the request handle. The context tracks attachment and holds applicable outstanding and connection slots. |
| Successful TCP transition | Retain the single allocation, expose its framed view | Existing TCP admission and UDP-result disposal apply. |
| COMPLETE | Free outgoing bytes and release slots before returning COMPLETE | Retain the completed result until one successful take or request destruction. Taking transfers independent ownership. |
| FAILED or CANCELLED | Free outgoing bytes and partial receive state, release all held slots with the existing release helper | Retain the request handle and terminal metadata. No result can be taken. |
| Context destruction | Free pending outgoing bytes and receive state, cancel, release slots and detach each request | The caller still destroys detached handles. An already completed request retains its takeable result. |
| Request destruction | Free any remaining outgoing/receive storage, release held slots and unlink when attached | Destroy any untaken completed result, free the handle, and accept a NULL handle. |

Extend cleanup shared by failure, cancellation and pending context detach to free and clear the outgoing storage. Release outgoing bytes separately on completion so the completed result is preserved. Request destruction must be safe after terminal cleanup and context destruction. The API has one driver per request, and callers serialize use of a context and its attached requests, including reading borrowed storage and destruction. Independent contexts can operate concurrently. Event outputs are caller-owned fixed-size objects with zero reserved fields. They carry no buffer or result ownership.

## Compatibility and adoption

The older G4 options proposal described zero as an implementation-selected default deadline source. This proposal resolves zero to no library deadline, preserving the shipped no-timeout default. It realizes the G4 already-expired rejection as the existing timeout error. The earlier G4 behavior left the outgoing ABI unspecified and described the adapter as owning socket mechanics. This additive contract defines the public wire handoff and places actual socket management with the caller. The G3 transitions, numeric resource policy, request layouts, socket-free single-driver behavior, result ownership, synchronous call and its per-transport timeout, CLI and binding surfaces retain their existing contracts.

A native caller initializes the endpoint and options, optionally obtains an absolute deadline, starts the request and gets the UDP bytes. It sends one datagram and feeds the corresponding UDP response with its observed peer. On NEED_TCP_FALLBACK it gets the framed query, writes it to a new TCP connection to the same endpoint, and feeds ordered response bytes, honoring consumption. Its timer can call the deadline check without waiting for input. On COMPLETE it takes the owned result and destroys it at end of use. It destroys the request on every exit and closes its sockets independently. Older callers using zero and explicit transport failures can continue to do so. Existing bindings require no changes for that path.

## Implementation and verification paths

| Path | Realization |
| --- | --- |
| `include/ratatoskr/dns.h` | Add the three declarations, the capability constant, and comments for borrowing and deadline behavior. |
| `src/protocols/dns/dns_client.c` | Build and retain the outgoing wire query, add getter/deadline check, use one deadline check in each feed, integrate disposal into existing terminal and context paths, add the capability bit. |
| `src/protocols/dns/dns_internal.h` | Add private request deadline and outgoing wire storage fields. |
| `src/protocols/dns/dns_clock.c`, `src/protocols/dns/CMakeLists.txt` | Put the platform clock helper in one isolated DNS source and register it with the local component. |
| `tests/dns/dns_caller_driven_tests.c`, `tests/CMakeLists.txt`, `tests/core/abi_tests.c` | Add public-ABI caller-driven cases and register them. Extend ABI checks for capability and use of additive exports. |
| `docs/dns.md`, `docs/abi.md` | Replace prior missing-feature descriptions with request usage, clock domain and borrowed lifetime, keeping synchronous and deferred-gate guidance accurate. |

Use the unchanged `src/protocols/dns/dns_builder.c` builder and current parser, context and blocking transport implementations. Verify the following against the approved design and existing CTest suite.

| Case | Expected observation |
| --- | --- |
| UDP success via public headers | Query is A/IN with the selected RD and one question. Return an ordinary matching answer using the ID from the wire view and take the complete result exactly once. |
| Correlated UDP TC and TCP success | Framed output prefix encodes exactly the UDP payload length and its body equals that payload. Feed response in pieces and check consumed bytes, PENDING, COMPLETE and result ownership. |
| Default, finite and already-expired deadlines | Zero permits operation and polling without expiry. A normal future deadline permits an early pending check. An already-expired start yields TIMEOUT, NULL, and leaves subsequent admission available. |
| Expiry without input and during receive | With a single expiration selected from the public clock, verify explicit check can fail a UDP request. For a separate TCP fallback, receive ordinary input at expiry and verify zero consumption, terminal transport timeout, no result and immediate slot reuse while the expired handle remains live. Verify the deadline is preserved through fallback. |
| Empty feeds, cancel, and destruction | In a live request, empty UDP is ignored and empty TCP reports pending, including after a partial TCP feed. An empty feed on an expired request reports TIMEOUT. Getter clears supplied outputs after cancellation, completion and pending context detachment. Destroy the detached handle and verify a separately completed request can still transfer its result after context destruction. |
| ABI and regression | Match old public layouts/version/SONAME and verify all three new exports and the capability bit. Rerun synchronous native and CLI UDP/TCP fixture checks. Run normal and sanitizer CTest when available. Run platform clock build and monotonic sample checks on supported targets. |

The trace is DNS-G13-001 to DNS-REQ-017–022 and model TR-VALIDATE-AND-BUILD/TR-SEND-UDP/TR-UDP-TC-FALLBACK, and DNS-G13-002 to TR-TERMINAL-ERROR and DNS-REQ-017/022/024. The orchestrator routes independent G4 binding representability and compatibility review, then applicable native verification and refreshed compatibility and documentation evidence for the implementation.

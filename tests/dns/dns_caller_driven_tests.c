#include <ratatoskr/dns.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(x)                                                               \
  do {                                                                         \
    if (!(x)) {                                                                \
      fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #x);                  \
      exit(1);                                                                 \
    }                                                                          \
  } while (0)

static const uint8_t address[] = {127, 0, 0, 1};
static ratos_dns_endpoint endpoint(void) {
  ratos_dns_endpoint ep;
  ratos_dns_endpoint_init(&ep);
  ep.family = RATOS_DNS_ADDRESS_FAMILY_IPV4;
  ep.port = 53;
  ep.address = address;
  ep.address_len = sizeof address;
  return ep;
}
static ratos_dns_request *start(ratos_context *ctx, ratos_dns_endpoint *ep,
                                uint64_t deadline) {
  ratos_dns_request_options options;
  ratos_dns_request *request = NULL;
  ratos_dns_request_options_init(&options);
  options.upstream = ep;
  options.deadline_monotonic_ns = deadline;
  CHECK(ratos_dns_request_start(ctx, "example.com", &options, &request) ==
        RATOS_OK);
  CHECK(request != NULL);
  return request;
}
static size_t response(ratos_dns_request *request, uint8_t *buf,
                       int truncated) {
  const uint8_t *query = NULL;
  size_t len = 0;
  static const uint8_t answer[] = {0xc0, 0x0c, 0, 1, 0,   1, 0, 0,
                                   0,    60,   0, 4, 192, 0, 2, 1};
  CHECK(ratos_dns_request_get_query(request, &query, &len) == RATOS_OK);
  CHECK(len > 16 && len < 256);
  CHECK(query[4] == 0 && query[5] == 1);
  CHECK(query[len - 4] == 0 && query[len - 3] == 1 && query[len - 2] == 0 &&
        query[len - 1] == 1);
  memcpy(buf, query, len);
  buf[2] = (uint8_t)(0x80 | (query[2] & 1) | (truncated ? 2 : 0));
  buf[3] = 0x80;
  if (!truncated) {
    buf[7] = 1;
    memcpy(buf + len, answer, sizeof answer);
    len += sizeof answer;
  }
  return len;
}
static void invalid_view(ratos_dns_request *request) {
  const uint8_t *p = address;
  size_t n = 123;
  CHECK(ratos_dns_request_get_query(request, &p, &n) ==
        RATOS_ERROR_INVALID_ARGUMENT);
  CHECK(p == NULL && n == 0);
  p = address;
  CHECK(ratos_dns_request_get_query(request, &p, NULL) ==
        RATOS_ERROR_INVALID_ARGUMENT);
  CHECK(p == NULL);
  n = 123;
  CHECK(ratos_dns_request_get_query(request, NULL, &n) ==
        RATOS_ERROR_INVALID_ARGUMENT);
  CHECK(n == 0);
}
static void check_result(ratos_dns_result *result, uint16_t id) {
  CHECK(result != NULL);
  CHECK(ratos_dns_result_transaction_id(result) == id);
  CHECK(ratos_dns_result_count(result) == 1);
  CHECK(ratos_dns_record_type(ratos_dns_result_record(result, 0)) ==
        RATOS_DNS_A);
  CHECK(strcmp(ratos_dns_result_query_name(result), "example.com") == 0);
}
static void udp_success(void) {
  ratos_context *ctx = ratos_context_create();
  ratos_dns_endpoint ep = endpoint();
  ratos_dns_event event;
  ratos_dns_request *r;
  ratos_dns_result *result = NULL;
  uint8_t msg[512];
  size_t n;
  uint16_t id;
  CHECK(ctx != NULL);
  r = start(ctx, &ep, 0);
  CHECK(ratos_dns_request_check_deadline(r, &event) == RATOS_OK &&
        event.kind == RATOS_DNS_EVENT_PENDING);
  CHECK(ratos_dns_request_receive_udp(r, NULL, 0, &ep, &event) == RATOS_OK &&
        event.kind == RATOS_DNS_EVENT_IGNORED_NONMATCHING);
  n = response(r, msg, 0);
  id = (uint16_t)((msg[0] << 8) | msg[1]);
  CHECK(ratos_dns_request_receive_udp(r, msg, n, &ep, &event) == RATOS_OK &&
        event.kind == RATOS_DNS_EVENT_COMPLETE);
  invalid_view(r);
  ratos_context_destroy(ctx);
  CHECK(ratos_dns_request_take_result(r, &result) == RATOS_OK);
  check_result(result, id);
  {
    ratos_dns_result *again = result;
    CHECK(ratos_dns_request_take_result(r, &again) ==
              RATOS_ERROR_INVALID_ARGUMENT &&
          again == NULL);
  }
  ratos_dns_request_destroy(r);
  check_result(result, id);
  ratos_dns_result_destroy(result);
}
static void tcp_success(void) {
  ratos_context *ctx = ratos_context_create();
  ratos_dns_endpoint ep = endpoint();
  ratos_dns_event event;
  ratos_dns_request *r;
  ratos_dns_result *result = NULL;
  const uint8_t *q;
  size_t qlen, n, used;
  uint8_t query[256], msg[512], frame[520];
  uint16_t id;
  CHECK(ctx != NULL);
  r = start(ctx, &ep, 0);
  CHECK(ratos_dns_request_get_query(r, &q, &qlen) == RATOS_OK);
  CHECK(qlen < sizeof query);
  memcpy(query, q, qlen);
  n = response(r, msg, 0);
  id = (uint16_t)((msg[0] << 8) | msg[1]);
  msg[2] |= 2;
  msg[7] = 0;
  CHECK(ratos_dns_request_receive_udp(r, msg, qlen, &ep, &event) == RATOS_OK &&
        event.kind == RATOS_DNS_EVENT_NEED_TCP_FALLBACK);
  CHECK(ratos_dns_request_get_query(r, &q, &used) == RATOS_OK);
  CHECK(used == qlen + 2 && q[0] == (qlen >> 8) && q[1] == (qlen & 255) &&
        memcmp(q + 2, query, qlen) == 0);
  msg[2] &= (uint8_t)~2;
  msg[7] = 1;
  frame[0] = (uint8_t)(n >> 8);
  frame[1] = (uint8_t)n;
  memcpy(frame + 2, msg, n);
  frame[n + 2] = 0xaa;
  frame[n + 3] = 0xbb;
  CHECK(ratos_dns_request_receive_tcp(r, frame, 1, &used, &event) == RATOS_OK &&
        used == 1 && event.kind == RATOS_DNS_EVENT_PENDING);
  used = 42;
  CHECK(ratos_dns_request_receive_tcp(r, NULL, 0, &used, &event) == RATOS_OK &&
        used == 0 && event.kind == RATOS_DNS_EVENT_PENDING);
  CHECK(ratos_dns_request_receive_tcp(r, frame + 1, 2, &used, &event) ==
            RATOS_OK &&
        used == 2 && event.kind == RATOS_DNS_EVENT_PENDING);
  used = 42;
  CHECK(ratos_dns_request_receive_tcp(r, NULL, 0, &used, &event) == RATOS_OK &&
        used == 0 && event.kind == RATOS_DNS_EVENT_PENDING);
  CHECK(ratos_dns_request_receive_tcp(r, frame + 3, n + 1, &used, &event) ==
            RATOS_OK &&
        used == n - 1 && event.kind == RATOS_DNS_EVENT_COMPLETE);
  invalid_view(r);
  CHECK(ratos_dns_request_take_result(r, &result) == RATOS_OK);
  ratos_dns_request_destroy(r);
  ratos_context_destroy(ctx);
  check_result(result, id);
  ratos_dns_result_destroy(result);
}
static void cancellation(void) {
  ratos_context *ctx = ratos_context_create();
  ratos_dns_endpoint ep = endpoint();
  ratos_dns_event event;
  ratos_dns_request *r;
  CHECK(ctx != NULL);
  r = start(ctx, &ep, 0);
  CHECK(ratos_dns_request_cancel(r, &event) == RATOS_OK &&
        event.kind == RATOS_DNS_EVENT_CANCELLED);
  invalid_view(r);
  ratos_dns_request_destroy(r);
  r = start(ctx, &ep, 0);
  ratos_context_destroy(ctx);
  CHECK(ratos_dns_request_get_state(r) == RATOS_DNS_REQUEST_STATE_CANCELLED);
  invalid_view(r);
  ratos_dns_request_destroy(r);
}
static void wait_until(uint64_t deadline) {
  uint64_t now = 0;
  unsigned long count = 0;
  do {
    CHECK(ratos_dns_monotonic_now_ns(&now) == RATOS_OK);
    CHECK(++count < 100000000UL);
  } while (now < deadline);
}
static void timeout_event(const ratos_dns_event *e) {
  CHECK(e->kind == RATOS_DNS_EVENT_TERMINAL_ERROR &&
        e->state == RATOS_DNS_REQUEST_STATE_FAILED &&
        e->error_class == RATOS_DNS_ERROR_CLASS_TRANSPORT &&
        e->transport_failure == RATOS_DNS_TRANSPORT_FAILURE_TIMEOUT);
}
static void deadlines(void) {
  ratos_context *ctx = ratos_context_create();
  ratos_dns_endpoint ep = endpoint();
  ratos_dns_request_options options;
  ratos_dns_request *r = NULL, *other;
  ratos_dns_event event;
  ratos_dns_result *result = NULL;
  uint64_t now, deadline;
  uint8_t msg[512], frame[514];
  size_t n, used, query_len;
  CHECK(ctx != NULL);
  CHECK(ratos_dns_monotonic_now_ns(NULL) == RATOS_ERROR_INVALID_ARGUMENT);
  CHECK(ratos_dns_monotonic_now_ns(&now) == RATOS_OK && now > 1);
  ratos_dns_request_options_init(&options);
  options.upstream = &ep;
  options.deadline_monotonic_ns = now - 1;
  r = (ratos_dns_request *)ctx;
  CHECK(ratos_dns_request_start(ctx, "example.com", &options, &r) ==
            RATOS_ERROR_TIMEOUT &&
        r == NULL);
  CHECK(ratos_dns_monotonic_now_ns(&now) == RATOS_OK);
  deadline = now + 300000000ULL;
  r = start(ctx, &ep, deadline);
  CHECK(ratos_dns_request_check_deadline(r, &event) == RATOS_OK &&
        event.kind == RATOS_DNS_EVENT_PENDING);
  wait_until(deadline);
  CHECK(ratos_dns_request_check_deadline(r, &event) == RATOS_ERROR_TIMEOUT);
  timeout_event(&event);
  ratos_dns_request_destroy(r);
  CHECK(ratos_dns_monotonic_now_ns(&now) == RATOS_OK);
  deadline = now + 300000000ULL;
  r = start(ctx, &ep, deadline);
  n = response(r, msg, 0);
  frame[0] = (uint8_t)(n >> 8);
  frame[1] = (uint8_t)n;
  memcpy(frame + 2, msg, n);
  query_len = n - 16;
  msg[2] |= 2;
  msg[7] = 0;
  CHECK(ratos_dns_request_receive_udp(r, msg, query_len, &ep, &event) ==
            RATOS_OK &&
        event.kind == RATOS_DNS_EVENT_NEED_TCP_FALLBACK);
  wait_until(deadline);
  used = 99;
  CHECK(ratos_dns_request_receive_tcp(r, frame, n + 2, &used, &event) ==
            RATOS_ERROR_TIMEOUT &&
        used == 0);
  timeout_event(&event);
  CHECK(ratos_dns_request_take_result(r, &result) ==
            RATOS_ERROR_INVALID_ARGUMENT &&
        result == NULL);
  other = start(ctx, &ep, 0);
  ratos_dns_request_destroy(other);
  ratos_dns_request_destroy(r);
  ratos_context_destroy(ctx);
}
int main(void) {
  CHECK((ratos_dns_capabilities() & RATOS_DNS_CAP_CALLER_DRIVEN_QUERY) != 0);
  invalid_view(NULL);
  udp_success();
  tcp_success();
  cancellation();
  deadlines();
  puts("caller-driven DNS tests passed");
  return 0;
}

#ifndef _WIN32
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include <time.h>
#else
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#include <windows.h>
#endif
#include <stdint.h>
#include "ratatoskr/dns.h"

ratos_error ratos_dns_monotonic_now_ns(uint64_t *out_now_ns) {
    if (out_now_ns == NULL) return RATOS_ERROR_INVALID_ARGUMENT;
    *out_now_ns = 0u;
#ifdef _WIN32
    {
        ULONGLONG millis = GetTickCount64();
        if (millis > UINT64_MAX / UINT64_C(1000000)) return RATOS_ERROR_GENERIC;
        *out_now_ns = (uint64_t)millis * UINT64_C(1000000);
        return RATOS_OK;
    }
#else
    {
        struct timespec ts;
        uint64_t seconds, fraction;
        if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0 || ts.tv_sec < 0 ||
            ts.tv_nsec < 0 || ts.tv_nsec >= 1000000000L) return RATOS_ERROR_GENERIC;
        seconds = (uint64_t)ts.tv_sec;
        fraction = (uint64_t)ts.tv_nsec;
        if (seconds > (UINT64_MAX - fraction) / UINT64_C(1000000000)) return RATOS_ERROR_GENERIC;
        *out_now_ns = seconds * UINT64_C(1000000000) + fraction;
        return RATOS_OK;
    }
#endif
}

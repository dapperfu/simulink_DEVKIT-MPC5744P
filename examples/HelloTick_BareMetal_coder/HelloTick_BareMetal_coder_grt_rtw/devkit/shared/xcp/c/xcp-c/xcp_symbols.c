/* xcp_symbols.c - bind XCP_MEAS / XCP_CAL records to event channels.
 *
 * The linker provides __start_xcp_symbols and __stop_xcp_symbols when any
 * translation unit emits section xcp_symbols. Both symbols are weak so an
 * image with no annotations still links.
 */
#include <string.h>
#include "xcp.h"

#if defined(__GNUC__)
extern const xcp_symbol_t __start_xcp_symbols[] __attribute__((weak));
extern const xcp_symbol_t __stop_xcp_symbols[] __attribute__((weak));
#else
static const xcp_symbol_t xcp_no_syms[1];
#define __start_xcp_symbols xcp_no_syms
#define __stop_xcp_symbols xcp_no_syms
#endif

static xcp_event_desc_t sym_events[XCP_MAX_EVENT];

/*
 * Purpose: Turn an event name into the XCP cycle and unit GET_DAQ_EVENT_INFO reports.
 * Rationale: Names are rate_<ms>ms (or the older <ms>ms). Cycle is one byte, so a
 *            period above 255 ms uses a coarser ASAM unit: 7 = 10 ms, 8 = 100 ms.
 * Assumptions: A name that is not a millisecond period stays sporadic (cycle 0, unit 6).
 * Constraints: Cycle 0 means not cyclic.
 * Reference: Req: SRS012, plans/20261225_014957_library-tofix-closeout.md
 */
static void event_timing(const char *name, uint8_t *cycle, uint8_t *unit)
{
    const char *p = name;
    unsigned ms = 0;

    *cycle = 0;
    *unit = 6;
    if (!name)
        return;
    if (strncmp(name, "rate_", 5) == 0)
        p = name + 5;
    if (*p < '0' || *p > '9')
        return;
    while (*p >= '0' && *p <= '9') {
        ms = ms * 10U + (unsigned)(*p - '0');
        if (ms > 25500U)
            return;
        p++;
    }
    if ((ms == 0U) || (strcmp(p, "ms") != 0))
        return;
    if (ms <= 255U) {
        *cycle = (uint8_t)ms;
        *unit = 6;
    } else if (((ms % 10U) == 0U) && ((ms / 10U) <= 255U)) {
        *cycle = (uint8_t)(ms / 10U);
        *unit = 7;
    } else if (((ms % 100U) == 0U) && ((ms / 100U) <= 255U)) {
        *cycle = (uint8_t)(ms / 100U);
        *unit = 8;
    }
}

uint16_t xcp_symbol_count(void)
{
#if defined(__GNUC__)
    if (!__start_xcp_symbols || !__stop_xcp_symbols || &__stop_xcp_symbols[0] < &__start_xcp_symbols[0])
        return 0;
    return (uint16_t)(__stop_xcp_symbols - __start_xcp_symbols);
#else
    return 0;
#endif
}

void xcp_symbols_bind(void)
{
    const xcp_symbol_t *s;
    const xcp_symbol_t *end;
    uint8_t n = 0;

    if (xcp_symbol_count() == 0)
        return;
    s = __start_xcp_symbols;
    end = __stop_xcp_symbols;
    for (; s < end; s++) {
        uint8_t i;
        if (!s->event || s->event[0] == '\0')
            continue;
        for (i = 0; i < n; i++) {
            if (strcmp(sym_events[i].name, s->event) == 0)
                break;
        }
        if (i < n)
            continue;
        if (n >= XCP_MAX_EVENT)
            break;
        sym_events[n].name = s->event;
        event_timing(s->event, &sym_events[n].cycle, &sym_events[n].unit);
        n++;
    }
    if (n)
        xcp_set_events(sym_events, n);
}

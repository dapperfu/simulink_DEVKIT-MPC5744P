/* xcp_core.c - XCP protocol layer (slave): CAL + dynamic DAQ.
 *
 * Portable C99, no heap, no OS. Multi-byte protocol fields use the
 * target's native byte order (announced in CONNECT), as XCP specifies.
 *
 * Command numbers and ERR_CMD_UNKNOWN (0x20) match the public pyxcp
 * constants: https://github.com/christoph2/pyxcp (pyxcp command / error codes).
 */
#include <string.h>
#include "xcp.h"

#if XCP_MAX_CTO < 8 || XCP_MAX_CTO > 255
#  error "XCP_MAX_CTO must be 8..255"
#endif
#if XCP_MAX_DTO < 8 || XCP_MAX_DTO > 65535
#  error "XCP_MAX_DTO must be 8..65535"
#endif
#if XCP_MAX_ODT > 252
#  error "XCP_MAX_ODT must be <= 252 (absolute ODT number is the PID)"
#endif

/* ---- command codes ------------------------------------------------------ */
#define CC_CONNECT                 0xFF
#define CC_DISCONNECT              0xFE
#define CC_GET_STATUS              0xFD
#define CC_SYNCH                   0xFC
#define CC_GET_COMM_MODE_INFO      0xFB
#define CC_GET_ID                  0xFA
#define CC_SET_MTA                 0xF6
#define CC_UPLOAD                  0xF5
#define CC_SHORT_UPLOAD            0xF4
#define CC_BUILD_CHECKSUM          0xF3
#define CC_DOWNLOAD                0xF0
#define CC_SHORT_DOWNLOAD          0xED
#define CC_SET_CAL_PAGE            0xEB
#define CC_GET_CAL_PAGE            0xEA
#define CC_SET_DAQ_PTR             0xE2
#define CC_WRITE_DAQ               0xE1
#define CC_SET_DAQ_LIST_MODE       0xE0
#define CC_GET_DAQ_LIST_MODE       0xDF
#define CC_START_STOP_DAQ_LIST     0xDE
#define CC_START_STOP_SYNCH        0xDD
#define CC_GET_DAQ_CLOCK           0xDC
#define CC_GET_DAQ_PROCESSOR_INFO  0xDA
#define CC_GET_DAQ_RESOLUTION_INFO 0xD9
#define CC_GET_DAQ_EVENT_INFO      0xD7
#define CC_FREE_DAQ                0xD6
#define CC_ALLOC_DAQ               0xD5
#define CC_ALLOC_ODT               0xD4
#define CC_ALLOC_ODT_ENTRY         0xD3
/* The rest of the standard command set (ASAM MCD-1 XCP, same numbers as
 * pyxcp's Command enum). These are recognized even when this slave does not
 * offer the resource, so a master can tell "not available" from "unknown". */
#define CC_SET_REQUEST             0xF9
#define CC_GET_SEED                0xF8
#define CC_UNLOCK                  0xF7
#define CC_TRANSPORT_LAYER_CMD     0xF2
#define CC_USER_CMD                0xF1
#define CC_DOWNLOAD_NEXT           0xEF
#define CC_DOWNLOAD_MAX            0xEE
#define CC_MODIFY_BITS             0xEC
#define CC_GET_PAG_PROCESSOR_INFO  0xE9
#define CC_GET_SEGMENT_INFO        0xE8
#define CC_GET_PAGE_INFO           0xE7
#define CC_SET_SEGMENT_MODE        0xE6
#define CC_GET_SEGMENT_MODE        0xE5
#define CC_COPY_CAL_PAGE           0xE4
#define CC_CLEAR_DAQ_LIST          0xE3
#define CC_READ_DAQ                0xDB
#define CC_GET_DAQ_LIST_INFO       0xD8
#define CC_PROGRAM_START           0xD2
#define CC_PROGRAM_VERIFY          0xC8
#define CC_WRITE_DAQ_MULTIPLE      0xC7
#define CC_TIME_CORRELATION_PROPERTIES 0xC6

#define PID_RES 0xFF
#define PID_ERR 0xFE

#define ERR_CMD_SYNCH        0x00
#define ERR_CMD_UNKNOWN      0x20
#define ERR_CMD_SYNTAX       0x21
#define ERR_OUT_OF_RANGE     0x22
#define ERR_WRITE_PROTECTED  0x23
#define ERR_ACCESS_DENIED    0x24
#define ERR_MODE_NOT_VALID   0x27
#define ERR_SEQUENCE         0x29
#define ERR_DAQ_CONFIG       0x2A
#define ERR_MEMORY_OVERFLOW  0x30
#define ERR_PAGE_NOT_VALID   0x26
#define ERR_RESOURCE_TEMPORARY_NOT_ACCESSIBLE 0x33

/* DAQ list mode bits (SET/GET_DAQ_LIST_MODE) */
#define DAQ_MODE_SELECTED   0x01
#define DAQ_MODE_DIRECTION  0x02
#define DAQ_MODE_TIMESTAMP  0x10
#define DAQ_MODE_PID_OFF    0x20
#define DAQ_MODE_RUNNING    0x40

#define RESOURCE_CAL_PAG 0x01
#define RESOURCE_DAQ     0x04

#define TS_SIZE (XCP_ENABLE_TIMESTAMP ? 4 : 0)


#if XCP_ENABLE_LOCK
#  define LOCK()   xcp_port_lock()
#  define UNLOCK() xcp_port_unlock()
#else
#  define LOCK()   ((void)0)
#  define UNLOCK() ((void)0)
#endif

typedef xcp_entry_t entry_t;
typedef xcp_odt_t odt_t;
typedef xcp_daq_t daq_t;

static xcp_server_t xcp_default_server;

xcp_server_t *xcp_server_default(void) { return &xcp_default_server; }

/* Largest ODT entry this server accepts: one DTO less PID and timestamp. */
static uint8_t max_entry(const xcp_server_t *s)
{
    uint16_t m = (uint16_t)(s->max_dto - 1u - TS_SIZE);
    return (uint8_t)(m > 255u ? 255u : m);
}

/* ---- helpers --------------------------------------------------------------- */
static uint16_t get16(const uint8_t *p) { uint16_t v; memcpy(&v, p, 2); return v; }
static uint32_t get32(const uint8_t *p) { uint32_t v; memcpy(&v, p, 4); return v; }
static void put16(uint8_t *p, uint16_t v) { memcpy(p, &v, 2); }
static void put32(uint8_t *p, uint32_t v) { memcpy(p, &v, 4); }

static uint8_t big_endian(void)
{
    const uint16_t one = 1;
    return *(const uint8_t *)&one == 0;
}

static void daq_free(xcp_server_t *s)
{
    s->running = 0;
    s->n_daq = 0;
    s->n_odt = 0;
    s->n_entry = 0;
    s->wr_entry = 0;
    s->wr_end = 0;
}

static void daq_stop_all(xcp_server_t *s)
{
    uint16_t i;
    for (i = 0; i < s->n_daq; i++)
        s->daq[i].mode &= (uint8_t)~(DAQ_MODE_RUNNING | DAQ_MODE_SELECTED);
    s->running = 0;
}

/* A list is startable when every ODT fits into one DTO. */
static uint8_t daq_valid(const xcp_server_t *s, const daq_t *d)
{
    uint8_t o;
    for (o = 0; o < d->n_odt; o++) {
        const odt_t *odt = &s->odt[d->first_odt + o];
        uint16_t len = 1, e;
        if (o == 0 && (d->mode & DAQ_MODE_TIMESTAMP))
            len += TS_SIZE;
        for (e = 0; e < odt->n_entries; e++)
            len += s->entry[odt->first_entry + e].size;
        if (len > s->max_dto)
            return 0;
    }
    return 1;
}

static void daq_start(xcp_server_t *s, daq_t *d)
{
    if (!(d->mode & DAQ_MODE_RUNNING)) {
        d->mode |= DAQ_MODE_RUNNING;
        d->ps_count = 0;
        s->running++;
    }
}

static void daq_stop(xcp_server_t *s, daq_t *d)
{
    if (d->mode & DAQ_MODE_RUNNING) {
        d->mode &= (uint8_t)~DAQ_MODE_RUNNING;
        s->running--;
    }
}

/* ---- public API ------------------------------------------------------------ */
int xcp_server_init(xcp_server_t *s, xcp_send_fn send, void *ctx,
                    uint8_t max_cto, uint16_t max_dto, const char *station_id)
{
    if (!s || max_cto < 8u || max_cto > XCP_MAX_CTO || max_dto < 8u || max_dto > XCP_MAX_DTO)
        return -1;
    memset(s, 0, sizeof *s);
    s->send = send;
    s->send_ctx = ctx;
    s->max_cto = max_cto;
    s->max_dto = max_dto;
    s->station_id = station_id ? station_id : XCP_STATION_ID;
    xcp_symbols_bind();
    /*
     * Purpose: Give every server instance the event table bind built from XCP_MEAS.
     * Rationale: Bind writes the default server; CAN and UART servers are separate instances
     *            and otherwise report no named events.
     * Assumptions: Bind has filled xcp_default_server when any XCP_MEAS record is linked.
     * Constraints: The table is static in xcp_symbols.c and lives for the image.
     * Reference: Req: SRS012, plans/20261225_014957_library-tofix-closeout.md
     */
    if (s != &xcp_default_server && xcp_default_server.n_events)
        xcp_server_set_events(s, xcp_default_server.events, xcp_default_server.n_events);
    return 0;
}

uint16_t xcp_server_event_by_name(const xcp_server_t *s, const char *name)
{
    uint8_t i;
    if (!name || !s->events)
        return 0;
    for (i = 0; i < s->n_events; i++) {
        if (s->events[i].name && strcmp(s->events[i].name, name) == 0)
            return i;
    }
    return 0;
}

void xcp_server_set_events(xcp_server_t *s, const xcp_event_desc_t *events, uint8_t count)
{
    s->events = events;
    s->n_events = count;
}

uint8_t xcp_server_is_connected(const xcp_server_t *s) { return s->connected; }
uint8_t xcp_server_daq_running(const xcp_server_t *s) { return s->running; }

void xcp_server_disconnect(xcp_server_t *s)
{
    LOCK();
    daq_stop_all(s);
    s->connected = 0;
    UNLOCK();
}

void xcp_server_event(xcp_server_t *s, uint16_t event)
{
    uint16_t i;
#if XCP_ENABLE_TIMESTAMP
    uint32_t ts;
#endif
    if (!s->running)
        return;
    LOCK();
#if XCP_ENABLE_TIMESTAMP
    ts = xcp_port_timestamp();
#endif
    for (i = 0; i < s->n_daq; i++) {
        daq_t *d = &s->daq[i];
        uint8_t o;
        if (!(d->mode & DAQ_MODE_RUNNING) || d->event != event)
            continue;
        if (++d->ps_count < d->prescaler)
            continue;
        d->ps_count = 0;
        for (o = 0; o < d->n_odt; o++) {
            const odt_t *odt = &s->odt[d->first_odt + o];
            uint8_t *pkt = s->dto + XCP_TL_HEADROOM;
            uint8_t *p = pkt;
            uint16_t e;
            *p++ = (uint8_t)(d->first_odt + o);
#if XCP_ENABLE_TIMESTAMP
            if (o == 0 && (d->mode & DAQ_MODE_TIMESTAMP)) {
                put32(p, ts);
                p += 4;
            }
#endif
            for (e = 0; e < odt->n_entries; e++) {
                const entry_t *en = &s->entry[odt->first_entry + e];
                if (en->size) {
                    memcpy(p, en->ptr, en->size);
                    p += en->size;
                }
            }
            if (s->send)
                (void)s->send(s->send_ctx, pkt, (uint16_t)(p - pkt));
        }
    }
    UNLOCK();
}

/* Default calibration value check: accept whatever XCP_WRITE_ALLOWED accepted. Weak, so an
 * integration (e.g. the DEVKIT target's per-object range table) can replace it. */
__attribute__((weak)) uint8_t xcp_write_check(uint8_t *ptr, const uint8_t *data, uint8_t len)
{
    (void)ptr;
    (void)data;
    (void)len;
    return 0;
}

#define NEED(n) do { if (len < (n)) { err = ERR_CMD_SYNTAX; goto done; } } while (0)
#define FAIL(e) do { err = (e); goto done; } while (0)

void xcp_server_command(xcp_server_t *s, const uint8_t *c, uint16_t len)
{
    uint8_t *r = s->cto + XCP_TL_HEADROOM;
    uint16_t rl = 1;
    uint8_t err = 0xFF; /* 0xFF = no error */

    if (len == 0)
        return;

    LOCK();

    if (c[0] == CC_CONNECT) {
        NEED(2);
        daq_stop_all(s);
        daq_free(s);
        s->connected = 1;
        s->mta = 0;
        r[1] = RESOURCE_CAL_PAG | RESOURCE_DAQ;
        r[2] = big_endian();            /* bit0 byte order, AG = BYTE */
        r[3] = s->max_cto;
        put16(r + 4, s->max_dto);
        r[6] = 1;                       /* protocol layer version */
        r[7] = 1;                       /* transport layer version */
        rl = 8;
        goto done;
    }

    if (!s->connected) {
        /* Not connected: stay silent, as the standard requires. */
        UNLOCK();
        return;
    }

    switch (c[0]) {
    case CC_DISCONNECT:
        daq_stop_all(s);
        s->connected = 0;
        break;

    case CC_GET_STATUS:
        r[1] = (uint8_t)((s->running ? 0x40 : 0x00) | s->session);
        r[2] = 0;                       /* nothing protected */
        r[3] = 0;
        put16(r + 4, 0);
        rl = 6;
        break;

    case CC_SYNCH:
        FAIL(ERR_CMD_SYNCH);

    case CC_GET_COMM_MODE_INFO:
        memset(r + 1, 0, 7);
        r[7] = 0x10;                    /* driver version 1.0 */
        rl = 8;
        break;

    case CC_GET_ID:
        NEED(2);
        memset(r + 1, 0, 7);
        if (c[1] <= 1) {                /* 0: ASCII id, 1: A2L name w/o path */
            /* The MTA points at const data; UPLOAD only reads it. */
            s->mta = (uint8_t *)(uintptr_t)s->station_id;
            put32(r + 4, (uint32_t)strlen(s->station_id));
        }
        rl = 8;
        break;

    case CC_SET_MTA:
        NEED(8);
        s->mta = XCP_ADDR_TO_PTR(get32(c + 4), c[3]);
        break;

    case CC_UPLOAD:
        NEED(2);
        if (c[1] > s->max_cto - 1)
            FAIL(ERR_OUT_OF_RANGE);
        if (!XCP_READ_ALLOWED(s->mta, c[1]))
            FAIL(ERR_ACCESS_DENIED);
        memcpy(r + 1, s->mta, c[1]);
        s->mta += c[1];
        rl = (uint16_t)(1 + c[1]);
        break;

    case CC_SHORT_UPLOAD:
        NEED(8);
        if (c[1] > s->max_cto - 1)
            FAIL(ERR_OUT_OF_RANGE);
        s->mta = XCP_ADDR_TO_PTR(get32(c + 4), c[3]);
        if (!XCP_READ_ALLOWED(s->mta, c[1]))
            FAIL(ERR_ACCESS_DENIED);
        memcpy(r + 1, s->mta, c[1]);
        s->mta += c[1];
        rl = (uint16_t)(1 + c[1]);
        break;

    case CC_BUILD_CHECKSUM: {
        uint32_t n, sum = 0;
        NEED(8);
        n = get32(c + 4);
        if (!XCP_READ_ALLOWED(s->mta, n))
            FAIL(ERR_ACCESS_DENIED);
        while (n--)
            sum += *s->mta++;
        r[1] = 0x01;                    /* XCP_ADD_11 */
        r[2] = 0;
        r[3] = 0;
        put32(r + 4, sum & 0xFFu);
        rl = 8;
        break;
    }

    case CC_DOWNLOAD:
        NEED(2);
        if (c[1] > s->max_cto - 2)
            FAIL(ERR_OUT_OF_RANGE);
        NEED((uint16_t)(2 + c[1]));
        if (!XCP_WRITE_ALLOWED(s->mta, c[1]))
            FAIL(ERR_WRITE_PROTECTED);
        {
            uint8_t chk = XCP_WRITE_CHECK(s->mta, c + 2, c[1]);
            if (chk != 0)
                FAIL(chk);
        }
        memcpy(s->mta, c + 2, c[1]);
        s->mta += c[1];
        break;

    case CC_SHORT_DOWNLOAD:
        NEED(8);
        if (c[1] > s->max_cto - 8)
            FAIL(ERR_OUT_OF_RANGE);
        NEED((uint16_t)(8 + c[1]));
        s->mta = XCP_ADDR_TO_PTR(get32(c + 4), c[3]);
        if (!XCP_WRITE_ALLOWED(s->mta, c[1]))
            FAIL(ERR_WRITE_PROTECTED);
        {
            uint8_t chk = XCP_WRITE_CHECK(s->mta, c + 8, c[1]);
            if (chk != 0)
                FAIL(chk);
        }
        memcpy(s->mta, c + 8, c[1]);
        s->mta += c[1];
        break;

    case CC_SET_CAL_PAGE:               /* single page: accept segment 0 page 0 */
        NEED(4);
        if (c[2] != 0 || c[3] != 0)
            FAIL(ERR_OUT_OF_RANGE);
        break;

    case CC_GET_CAL_PAGE:
        r[1] = 0;
        r[2] = 0;
        r[3] = 0;
        rl = 4;
        break;

    /* ---- DAQ ------------------------------------------------------------ */
    case CC_FREE_DAQ:
        daq_free(s);
        break;

    case CC_ALLOC_DAQ: {
        uint16_t n, i;
        NEED(4);
        n = get16(c + 2);
        if (s->n_daq != 0 || s->n_odt != 0)
            FAIL(ERR_SEQUENCE);
        if (n > XCP_MAX_DAQ)
            FAIL(ERR_MEMORY_OVERFLOW);
        for (i = 0; i < n; i++) {
            memset(&s->daq[i], 0, sizeof s->daq[i]);
            s->daq[i].prescaler = 1;
        }
        s->n_daq = n;
        break;
    }

    case CC_ALLOC_ODT: {
        uint16_t d;
        uint8_t n, i;
        NEED(5);
        d = get16(c + 2);
        n = c[4];
        if (d >= s->n_daq)
            FAIL(ERR_OUT_OF_RANGE);
        if (s->daq[d].n_odt != 0 || s->n_entry != 0)
            FAIL(ERR_SEQUENCE);
        if ((uint16_t)(s->n_odt + n) > XCP_MAX_ODT)
            FAIL(ERR_MEMORY_OVERFLOW);
        s->daq[d].first_odt = (uint8_t)s->n_odt;
        s->daq[d].n_odt = n;
        for (i = 0; i < n; i++) {
            s->odt[s->n_odt + i].first_entry = 0;
            s->odt[s->n_odt + i].n_entries = 0;
        }
        s->n_odt = (uint16_t)(s->n_odt + n);
        break;
    }

    case CC_ALLOC_ODT_ENTRY: {
        uint16_t d, i;
        uint8_t n;
        odt_t *odt;
        NEED(6);
        d = get16(c + 2);
        n = c[5];
        if (d >= s->n_daq || c[4] >= s->daq[d].n_odt)
            FAIL(ERR_OUT_OF_RANGE);
        odt = &s->odt[s->daq[d].first_odt + c[4]];
        if (odt->n_entries != 0)
            FAIL(ERR_SEQUENCE);
        if ((uint32_t)s->n_entry + n > XCP_MAX_ODT_ENTRY)
            FAIL(ERR_MEMORY_OVERFLOW);
        odt->first_entry = s->n_entry;
        odt->n_entries = n;
        for (i = 0; i < n; i++) {
            s->entry[s->n_entry + i].ptr = 0;
            s->entry[s->n_entry + i].size = 0;
        }
        s->n_entry = (uint16_t)(s->n_entry + n);
        break;
    }

    case CC_SET_DAQ_PTR: {
        uint16_t d;
        const odt_t *odt;
        NEED(6);
        d = get16(c + 2);
        if (d >= s->n_daq || c[4] >= s->daq[d].n_odt)
            FAIL(ERR_OUT_OF_RANGE);
        odt = &s->odt[s->daq[d].first_odt + c[4]];
        if (c[5] >= odt->n_entries)
            FAIL(ERR_OUT_OF_RANGE);
        s->wr_entry = (uint16_t)(odt->first_entry + c[5]);
        s->wr_end = (uint16_t)(odt->first_entry + odt->n_entries);
        break;
    }

    case CC_WRITE_DAQ: {
        uint8_t *p;
        NEED(8);
        if (s->wr_entry >= s->wr_end)
            FAIL(ERR_SEQUENCE);
        if (s->running)
            FAIL(ERR_DAQ_CONFIG);
        if (c[2] > max_entry(s))
            FAIL(ERR_OUT_OF_RANGE);
        p = XCP_ADDR_TO_PTR(get32(c + 4), c[3]);
        if (!XCP_READ_ALLOWED(p, c[2]))
            FAIL(ERR_ACCESS_DENIED);
        s->entry[s->wr_entry].ptr = p;
        s->entry[s->wr_entry].size = c[2];
        s->wr_entry++;
        break;
    }

    case CC_SET_DAQ_LIST_MODE: {
        uint16_t d;
        daq_t *dq;
        NEED(8);
        d = get16(c + 2);
        if (d >= s->n_daq)
            FAIL(ERR_OUT_OF_RANGE);
        if (c[1] & (DAQ_MODE_DIRECTION | DAQ_MODE_PID_OFF))
            FAIL(ERR_MODE_NOT_VALID);   /* no STIM, PID always present */
#if !XCP_ENABLE_TIMESTAMP
        if (c[1] & DAQ_MODE_TIMESTAMP)
            FAIL(ERR_MODE_NOT_VALID);
#endif
        dq = &s->daq[d];
        if (dq->mode & DAQ_MODE_RUNNING)
            FAIL(ERR_DAQ_CONFIG);
        dq->mode = (uint8_t)((dq->mode & DAQ_MODE_SELECTED) | (c[1] & DAQ_MODE_TIMESTAMP));
        dq->event = get16(c + 4);
        dq->prescaler = c[6] ? c[6] : 1;
        break;
    }

    case CC_GET_DAQ_LIST_MODE: {
        uint16_t d;
        NEED(4);
        d = get16(c + 2);
        if (d >= s->n_daq)
            FAIL(ERR_OUT_OF_RANGE);
        r[1] = s->daq[d].mode;
        put16(r + 2, 0);
        put16(r + 4, s->daq[d].event);
        r[6] = s->daq[d].prescaler;
        r[7] = 0;
        rl = 8;
        break;
    }

    case CC_START_STOP_DAQ_LIST: {
        uint16_t d;
        daq_t *dq;
        NEED(4);
        d = get16(c + 2);
        if (d >= s->n_daq)
            FAIL(ERR_OUT_OF_RANGE);
        dq = &s->daq[d];
        if (c[1] == 0) {
            daq_stop(s, dq);
        } else if (c[1] == 1 || c[1] == 2) {
            if (!daq_valid(s, dq))
                FAIL(ERR_DAQ_CONFIG);
            if (c[1] == 1)
                daq_start(s, dq);
            else
                dq->mode |= DAQ_MODE_SELECTED;
        } else {
            FAIL(ERR_MODE_NOT_VALID);
        }
        r[1] = dq->first_odt;           /* FIRST_PID */
        rl = 2;
        break;
    }

    case CC_START_STOP_SYNCH: {
        uint16_t i;
        NEED(2);
        if (c[1] == 0) {
            daq_stop_all(s);
        } else if (c[1] == 1 || c[1] == 2) {
            for (i = 0; i < s->n_daq; i++) {
                daq_t *dq = &s->daq[i];
                if (dq->mode & DAQ_MODE_SELECTED) {
                    dq->mode &= (uint8_t)~DAQ_MODE_SELECTED;
                    if (c[1] == 1)
                        daq_start(s, dq);
                    else
                        daq_stop(s, dq);
                }
            }
        } else {
            FAIL(ERR_MODE_NOT_VALID);
        }
        break;
    }

    case CC_GET_DAQ_CLOCK:
        r[1] = 0;
        r[2] = 0;
        r[3] = 0;
#if XCP_ENABLE_TIMESTAMP
        put32(r + 4, xcp_port_timestamp());
#else
        put32(r + 4, 0);
#endif
        rl = 8;
        break;

    case CC_GET_DAQ_PROCESSOR_INFO:
        /* dynamic config, prescaler, optional timestamp */
        r[1] = (uint8_t)(0x01 | 0x02 | (XCP_ENABLE_TIMESTAMP ? 0x10 : 0x00));
        put16(r + 2, s->n_daq);          /* MAX_DAQ: currently allocated */
        put16(r + 4, s->n_events ? s->n_events : XCP_MAX_EVENT);
        r[6] = 0;                       /* MIN_DAQ */
        r[7] = 0;                       /* key: absolute ODT number, no AE */
        rl = 8;
        break;

    case CC_GET_DAQ_RESOLUTION_INFO:
        r[1] = 1;
        r[2] = max_entry(s);
        r[3] = 1;
        r[4] = 0;
        r[5] = (uint8_t)(XCP_ENABLE_TIMESTAMP ? (0x04 | (XCP_TIMESTAMP_UNIT << 4)) : 0);
        put16(r + 6, XCP_ENABLE_TIMESTAMP ? XCP_TIMESTAMP_TICKS : 0);
        rl = 8;
        break;

    case CC_GET_DAQ_EVENT_INFO: {
        uint16_t ev;
        const char *name = 0;
        NEED(4);
        ev = get16(c + 2);
        if (ev >= (s->n_events ? s->n_events : XCP_MAX_EVENT))
            FAIL(ERR_OUT_OF_RANGE);
        r[1] = 0x04;                    /* DAQ direction supported */
        r[2] = 0xFF;                    /* MAX_DAQ_LIST: no limit */
        r[3] = 0;
        r[4] = 0;
        r[5] = 0;
        r[6] = 0;
        if (ev < s->n_events) {
            name = s->events[ev].name;
            r[4] = s->events[ev].cycle;
            r[5] = s->events[ev].unit;
        }
        if (name) {
            r[3] = (uint8_t)strlen(name);
            s->mta = (uint8_t *)(uintptr_t)name;
        }
        rl = 7;
        break;
    }

    case CC_SET_REQUEST:
        /* Mode bits 0..2 are the store/clear requests. DAQ_RUNNING stays owned by the slave. */
        NEED(4);
        s->session = (uint8_t)(c[1] & 0x07);
        break;

    case CC_GET_SEED:
        /* No resource is protected, so the seed length is 0. */
        NEED(3);
        r[1] = 0;
        rl = 2;
        break;

    case CC_UNLOCK:
        /* Nothing is locked. Protection status remains 0. */
        NEED(2);
        r[1] = 0;
        rl = 2;
        break;

    case CC_TRANSPORT_LAYER_CMD:
    case CC_USER_CMD:
        /* No transport sub-commands and no user commands are defined. */
        FAIL(ERR_OUT_OF_RANGE);

    case CC_DOWNLOAD_NEXT:
    case CC_DOWNLOAD_MAX:
        /* Block transfer mode is not advertised in GET_COMM_MODE_INFO. */
        FAIL(ERR_SEQUENCE);

    case CC_MODIFY_BITS: {
        uint32_t v, ma, mx;
        uint8_t sh;
        NEED(6);
        sh = c[1];
        if (sh > 31)
            FAIL(ERR_OUT_OF_RANGE);
        if (!XCP_READ_ALLOWED(s->mta, 4) || !XCP_WRITE_ALLOWED(s->mta, 4))
            FAIL(ERR_ACCESS_DENIED);
        ma = get16(c + 2);
        mx = get16(c + 4);
        v = (uint32_t)s->mta[0] | ((uint32_t)s->mta[1] << 8) | ((uint32_t)s->mta[2] << 16) | ((uint32_t)s->mta[3] << 24);
        v = (v & ~(((uint32_t)ma) << sh)) ^ (((uint32_t)mx) << sh);
        {
            uint8_t nb[4], chk;
            nb[0] = (uint8_t)v; nb[1] = (uint8_t)(v >> 8); nb[2] = (uint8_t)(v >> 16); nb[3] = (uint8_t)(v >> 24);
            chk = XCP_WRITE_CHECK(s->mta, nb, 4);
            if (chk != 0)
                FAIL(chk);
        }
        s->mta[0] = (uint8_t)v;
        s->mta[1] = (uint8_t)(v >> 8);
        s->mta[2] = (uint8_t)(v >> 16);
        s->mta[3] = (uint8_t)(v >> 24);
        break;
    }

    case CC_GET_PAG_PROCESSOR_INFO:
        /* One segment, no freeze. */
        r[1] = 1;
        r[2] = 0;
        rl = 3;
        break;

    case CC_GET_SEGMENT_INFO:
        NEED(3);
        if (c[2] != 0)
            FAIL(ERR_OUT_OF_RANGE);
        memset(r + 1, 0, 7);
        if (c[1] == 0)
            r[2] = 1;                   /* MAX_PAGES */
        else if (c[1] > 2)
            FAIL(ERR_OUT_OF_RANGE);
        rl = 8;
        break;

    case CC_GET_PAGE_INFO:
        NEED(4);
        if (c[2] != 0 || c[3] != 0)
            FAIL(ERR_PAGE_NOT_VALID);
        r[1] = 0;
        r[2] = 0;
        rl = 3;
        break;

    case CC_SET_SEGMENT_MODE:
        NEED(3);
        if (c[1] != 0 || c[2] != 0)
            FAIL(ERR_MODE_NOT_VALID);
        break;

    case CC_GET_SEGMENT_MODE:
        NEED(3);
        if (c[2] != 0)
            FAIL(ERR_OUT_OF_RANGE);
        r[1] = 0;
        rl = 2;
        break;

    case CC_COPY_CAL_PAGE:
        NEED(5);
        if (c[1] != 0 || c[3] != 0)
            FAIL(ERR_OUT_OF_RANGE);
        if (c[2] != 0 || c[4] != 0)
            FAIL(ERR_PAGE_NOT_VALID);
        break;

    case CC_CLEAR_DAQ_LIST: {
        uint16_t d, i;
        daq_t *dq;
        NEED(4);
        d = get16(c + 2);
        if (d >= s->n_daq)
            FAIL(ERR_OUT_OF_RANGE);
        dq = &s->daq[d];
        daq_stop(s, dq);
        dq->mode = 0;
        for (i = 0; i < dq->n_odt; i++) {
            odt_t *o = &s->odt[dq->first_odt + i];
            uint16_t e;
            for (e = 0; e < o->n_entries; e++) {
                s->entry[o->first_entry + e].ptr = 0;
                s->entry[o->first_entry + e].size = 0;
            }
        }
        break;
    }

    case CC_READ_DAQ:
        if (s->wr_entry >= s->wr_end)
            FAIL(ERR_SEQUENCE);
        r[1] = 0xFF;
        r[2] = s->entry[s->wr_entry].size;
        r[3] = 0;
        put32(r + 4, (uint32_t)(uintptr_t)s->entry[s->wr_entry].ptr);
        s->wr_entry++;
        rl = 8;
        break;

    case CC_GET_DAQ_LIST_INFO:
        /* Dynamic DAQ only: there are no predefined lists. */
        FAIL(ERR_OUT_OF_RANGE);

    case CC_WRITE_DAQ_MULTIPLE: {
        uint8_t n, i;
        NEED(2);
        n = c[1];
        if (n == 0 || (uint16_t)(2 + (uint16_t)n * 7) > len)
            FAIL(ERR_OUT_OF_RANGE);
        for (i = 0; i < n; i++) {
            const uint8_t *e = c + 2 + (uint16_t)i * 7;
            uint8_t *p;
            if (s->wr_entry >= s->wr_end)
                FAIL(ERR_SEQUENCE);
            if (s->running)
                FAIL(ERR_DAQ_CONFIG);
            if (e[1] > max_entry(s))
                FAIL(ERR_OUT_OF_RANGE);
            p = XCP_ADDR_TO_PTR(get32(e + 3), e[2]);
            if (!XCP_READ_ALLOWED(p, e[1]))
                FAIL(ERR_ACCESS_DENIED);
            s->entry[s->wr_entry].ptr = p;
            s->entry[s->wr_entry].size = e[1];
            s->wr_entry++;
        }
        break;
    }

    case CC_TIME_CORRELATION_PROPERTIES:
        /* One free-running slave clock. No grandmaster, no sync. */
        memset(r + 1, 0, 7);
        r[1] = 0x01;
        r[2] = 0x01;
        rl = 8;
        break;

    default:
        /* PROGRAM_START (0xD2) through PROGRAM_VERIFY (0xC8): the PGM
         * resource is not set in CONNECT, so these are unavailable rather
         * than unknown. */
        if (c[0] <= CC_PROGRAM_START && c[0] >= CC_PROGRAM_VERIFY)
            FAIL(ERR_RESOURCE_TEMPORARY_NOT_ACCESSIBLE);
        FAIL(ERR_CMD_UNKNOWN);
    }

done:
    if (err != 0xFF) {
        r[0] = PID_ERR;
        r[1] = err;
        rl = 2;
    } else {
        r[0] = PID_RES;
    }
    if (s->send)
        (void)s->send(s->send_ctx, r, rl);
    UNLOCK();
}

/* ---- [LEN][CTR] framing --------------------------------------------------- */
uint8_t *xcp_frame(uint8_t *pkt, uint16_t len, uint16_t *ctr)
{
    uint8_t *f = pkt - XCP_TL_HEADROOM;
    uint16_t n = (*ctr)++;
    f[0] = (uint8_t)len;
    f[1] = (uint8_t)(len >> 8);
    f[2] = (uint8_t)n;
    f[3] = (uint8_t)(n >> 8);
    return f;
}

void xcp_deframer_reset(xcp_deframer_t *d)
{
    d->pos = 0;
    d->len = 0;
}

uint8_t xcp_deframer_busy(const xcp_deframer_t *d)
{
    return d->pos != 0;
}

void xcp_deframer_feed(xcp_deframer_t *d, const uint8_t *data, size_t n)
{
    xcp_server_t *s = d->srv ? d->srv : &xcp_default_server;
    while (n--) {
        uint8_t b = *data++;
        if (d->pos < 4) {
            d->hdr[d->pos++] = b;
            if (d->pos == 4) {
                d->len = (uint16_t)(d->hdr[0] | ((uint16_t)d->hdr[1] << 8));
                if (d->len == 0)
                    d->pos = 0;
            }
            continue;
        }
        /* Oversized frames are swallowed so a byte stream stays in sync. */
        if ((uint16_t)(d->pos - 4) < XCP_MAX_CTO)
            d->buf[d->pos - 4] = b;
        d->pos++;
        if ((uint16_t)(d->pos - 4) == d->len) {
            uint16_t len = d->len;
            d->pos = 0;
            if (len <= s->max_cto)
                xcp_server_command(s, d->buf, len);
        }
    }
}

/* ---- CAN glue --------------------------------------------------------------- */
static int can_send(void *ctx, uint8_t *pkt, uint16_t len)
{
    xcp_can_t *c = (xcp_can_t *)ctx;
    if (len > 8)
        return -1;
    return c->tx(c->tx_ctx, c->tx_id, pkt, (uint8_t)len);
}

int xcp_can_attach(xcp_can_t *c, xcp_server_t *s, xcp_can_tx_fn tx, void *ctx,
                   uint32_t tx_id, const char *station_id)
{
    if (!c || !s || !tx)
        return -1;
    c->srv = s;
    c->tx = tx;
    c->tx_ctx = ctx;
    c->tx_id = tx_id;
    return xcp_server_init(s, can_send, c, 8u, 8u, station_id);
}

void xcp_can_frame_rx(xcp_can_t *c, const uint8_t *data, uint8_t dlc)
{
    xcp_server_command(c->srv, data, dlc);
}

/* ---- default-instance API (single server per image) ----------------------- */
static xcp_can_t xcp_default_can;

void xcp_init(xcp_send_fn send, void *ctx)
{
    (void)xcp_server_init(&xcp_default_server, send, ctx, XCP_MAX_CTO, XCP_MAX_DTO, XCP_STATION_ID);
}
void xcp_set_events(const xcp_event_desc_t *events, uint8_t count)
{
    xcp_server_set_events(&xcp_default_server, events, count);
}
uint16_t xcp_event_by_name(const char *name) { return xcp_server_event_by_name(&xcp_default_server, name); }
void xcp_command(const uint8_t *pkt, uint16_t len) { xcp_server_command(&xcp_default_server, pkt, len); }
void xcp_event(uint16_t event) { xcp_server_event(&xcp_default_server, event); }
void xcp_disconnect(void) { xcp_server_disconnect(&xcp_default_server); }
uint8_t xcp_is_connected(void) { return xcp_server_is_connected(&xcp_default_server); }
uint8_t xcp_daq_running(void) { return xcp_server_daq_running(&xcp_default_server); }

void xcp_can_init(xcp_can_tx_fn tx, void *ctx, uint32_t tx_id)
{
    (void)xcp_can_attach(&xcp_default_can, &xcp_default_server, tx, ctx, tx_id, XCP_STATION_ID);
}
void xcp_can_rx(const uint8_t *data, uint8_t dlc) { xcp_can_frame_rx(&xcp_default_can, data, dlc); }

/*
 * Purpose: Deterministic host model of the dk_drivers.h interface.
 * Rationale: Simulation and SIL link this file in place of the MPC5744P
 *   drivers. Inputs come from a versioned vector file, every driver call is
 *   written to a trace file, and faults are injected from the same vectors, so
 *   runs are repeatable and comparable without touching target registers.
 * Assumptions: Single-threaded caller. Environment variable DK_HOST_VECTORS
 *   names the input vector file and DK_HOST_TRACE names the trace file; either
 *   may be unset, which means no stimulus or no trace.
 * Constraints: Fixed-size static tables only. Vector format "#dkvec,1" with
 *   rows step,resource,field,value. The step of a row is the per-resource call
 *   index (0 = first read of that resource), so it does not depend on rates.
 * Reference: Req: DP-011, SIL-002, SIL-002-1, SIL-003-1, ST-03, plans/20261222_125823_path-b-system-object-target.md
 */
#include "dk_drivers.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DK_NPADS      160U
#define DK_NADC_MOD   4U
#define DK_NADC_CH    16U
#define DK_NPIT       4U
#define DK_NSTM       1U
#define DK_NCAN       3U
#define DK_NMB        64U
#define DK_NUART      2U
#define DK_MAXVEC     4096U
#define DK_CANQ       32U
#define DK_UARTFIFO   256U

typedef struct {
    uint32_t step;
    char     res[20];
    char     field[16];
    char     val[160];
    uint8_t  used;
} dk_vec_t;

typedef struct {
    uint32_t id;
    uint8_t  ext;
    uint8_t  len;
    uint8_t  data[DK_CAN_MAX_DLC];
} dk_frame_t;

static dk_vec_t g_vec[DK_MAXVEC];
static uint32_t g_nvec;
static FILE    *g_trace;
static uint32_t g_refs;

static uint8_t  g_gpio_dir[DK_NPADS];
static uint8_t  g_gpio_out[DK_NPADS];
static uint32_t g_gpio_k[DK_NPADS];
static uint32_t g_adc_k[DK_NADC_MOD][DK_NADC_CH];
static uint32_t g_pit_load[DK_NPIT];
static uint32_t g_pit_step[DK_NPIT];
static uint32_t g_pit_k[DK_NPIT];
static uint16_t g_stm_pre[DK_NSTM];
static uint32_t g_stm_step[DK_NSTM];
static uint32_t g_stm_k[DK_NSTM];
static uint8_t  g_can_busoff[DK_NCAN];
static uint32_t g_can_mb_id[DK_NCAN][DK_NMB];
static uint32_t g_can_mb_mask[DK_NCAN][DK_NMB];
static uint8_t  g_can_mb_ext[DK_NCAN][DK_NMB];
static uint32_t g_can_mb_k[DK_NCAN][DK_NMB];
static dk_frame_t g_canq[DK_NCAN][DK_CANQ];
static uint32_t g_canq_n[DK_NCAN];
static uint8_t  g_canq_ovf[DK_NCAN];
static uint8_t  g_uart_fifo[DK_NUART][DK_UARTFIFO];
static uint32_t g_uart_n[DK_NUART];
static uint8_t  g_uart_ovf[DK_NUART];
static uint32_t g_uart_rk[DK_NUART];
static uint32_t g_uart_wk[DK_NUART];

static void dk_trace(uint32_t k, const char *res, const char *event, const char *value)
{
    if (g_trace != NULL) {
        (void)fprintf(g_trace, "%lu,%s,%s,%s\n", (unsigned long)k, res, event, value);
    }
}

static void dk_hex(char *out, size_t cap, const uint8_t *d, uint32_t n)
{
    uint32_t i;
    size_t pos = 0U;
    out[0] = '\0';
    for (i = 0U; (i < n) && ((pos + 3U) < cap); i++) {
        (void)snprintf(&out[pos], cap - pos, "%02X", (unsigned)d[i]);
        pos += 2U;
    }
}

static uint32_t dk_unhex(const char *s, uint8_t *d, uint32_t cap)
{
    uint32_t n = 0U;
    while ((s[0] != '\0') && (s[1] != '\0') && (n < cap)) {
        char b[3] = { s[0], s[1], '\0' };
        d[n] = (uint8_t)strtoul(b, NULL, 16);
        n++;
        s += 2;
    }
    return n;
}

static void dk_load_vectors(void)
{
    const char *path = getenv("DK_HOST_VECTORS");
    FILE *f;
    char line[256];
    g_nvec = 0U;
    if ((path == NULL) || (path[0] == '\0')) {
        return;
    }
    f = fopen(path, "r");
    if (f == NULL) {
        return;
    }
    while ((fgets(line, (int)sizeof line, f) != NULL) && (g_nvec < DK_MAXVEC)) {
        dk_vec_t *v = &g_vec[g_nvec];
        unsigned long step;
        if ((line[0] == '#') || (line[0] == '\n')) {
            continue;
        }
        if (sscanf(line, "%lu,%19[^,],%15[^,],%159[^\r\n]", &step, v->res, v->field, v->val) == 4) {
            v->step = (uint32_t)step;
            v->used = 0U;
            g_nvec++;
        }
    }
    (void)fclose(f);
}

static void dk_session_begin(void)
{
    if (g_refs == 0U) {
        const char *tp = getenv("DK_HOST_TRACE");
        (void)memset(g_gpio_dir, 0, sizeof g_gpio_dir);
        (void)memset(g_gpio_out, 0, sizeof g_gpio_out);
        (void)memset(g_gpio_k, 0, sizeof g_gpio_k);
        (void)memset(g_adc_k, 0, sizeof g_adc_k);
        (void)memset(g_pit_k, 0, sizeof g_pit_k);
        (void)memset(g_stm_k, 0, sizeof g_stm_k);
        (void)memset(g_can_busoff, 0, sizeof g_can_busoff);
        (void)memset(g_can_mb_k, 0, sizeof g_can_mb_k);
        (void)memset(g_canq_n, 0, sizeof g_canq_n);
        (void)memset(g_canq_ovf, 0, sizeof g_canq_ovf);
        (void)memset(g_uart_n, 0, sizeof g_uart_n);
        (void)memset(g_uart_ovf, 0, sizeof g_uart_ovf);
        (void)memset(g_uart_rk, 0, sizeof g_uart_rk);
        (void)memset(g_uart_wk, 0, sizeof g_uart_wk);
        dk_load_vectors();
        g_trace = NULL;
        if ((tp != NULL) && (tp[0] != '\0')) {
            g_trace = fopen(tp, "w");
            if (g_trace != NULL) {
                (void)fputs("#dkvec,1\n", g_trace);
            }
        }
    }
    g_refs++;
}

static void dk_session_end(void)
{
    if (g_refs > 0U) {
        g_refs--;
        if ((g_refs == 0U) && (g_trace != NULL)) {
            (void)fclose(g_trace);
            g_trace = NULL;
        }
    }
}

/* Last value row for res/field with step <= k (sample and hold). */
static const char *dk_hold(const char *res, const char *field, uint32_t k)
{
    const char *val = NULL;
    uint32_t i;
    for (i = 0U; i < g_nvec; i++) {
        if ((g_vec[i].step <= k) && (strcmp(g_vec[i].res, res) == 0) && (strcmp(g_vec[i].field, field) == 0)) {
            val = g_vec[i].val;
        }
    }
    return val;
}

/* Next unused event row for res/field with step <= k; consumed once. */
static const char *dk_event(const char *res, const char *field, uint32_t k)
{
    uint32_t i;
    for (i = 0U; i < g_nvec; i++) {
        dk_vec_t *v = &g_vec[i];
        if ((v->used == 0U) && (v->step <= k) && (strcmp(v->res, res) == 0) && (strcmp(v->field, field) == 0)) {
            v->used = 1U;
            return v->val;
        }
    }
    return NULL;
}

/* ---------------- GPIO ---------------- */

void dk_gpio_init(uint16_t pad, uint8_t dir, uint8_t pull, uint8_t initial)
{
    char res[20];
    char val[24];
    dk_session_begin();
    if (pad >= DK_NPADS) {
        return;
    }
    g_gpio_dir[pad] = dir;
    g_gpio_out[pad] = (uint8_t)(initial != 0U);
    g_gpio_k[pad] = 0U;
    (void)snprintf(res, sizeof res, "gpio.%u", (unsigned)pad);
    (void)snprintf(val, sizeof val, "%u:%u:%u", (unsigned)dir, (unsigned)pull, (unsigned)g_gpio_out[pad]);
    dk_trace(0U, res, "init", val);
}

void dk_gpio_write(uint16_t pad, uint8_t value)
{
    char res[20];
    if ((pad >= DK_NPADS) || (g_gpio_dir[pad] != DK_DIR_OUTPUT)) {
        return;
    }
    g_gpio_out[pad] = (uint8_t)(value != 0U);
    (void)snprintf(res, sizeof res, "gpio.%u", (unsigned)pad);
    dk_trace(g_gpio_k[pad], res, "write", (g_gpio_out[pad] != 0U) ? "1" : "0");
    g_gpio_k[pad]++;
}

uint8_t dk_gpio_read(uint16_t pad)
{
    char res[20];
    const char *v;
    uint8_t out;
    if (pad >= DK_NPADS) {
        return 0U;
    }
    (void)snprintf(res, sizeof res, "gpio.%u", (unsigned)pad);
    if (g_gpio_dir[pad] == DK_DIR_OUTPUT) {
        out = g_gpio_out[pad];
    } else {
        v = dk_hold(res, "value", g_gpio_k[pad]);
        out = (uint8_t)((v != NULL) && (atoi(v) != 0));
    }
    dk_trace(g_gpio_k[pad], res, "read", (out != 0U) ? "1" : "0");
    g_gpio_k[pad]++;
    return out;
}

void dk_gpio_deinit(uint16_t pad)
{
    char res[20];
    if (pad < DK_NPADS) {
        (void)snprintf(res, sizeof res, "gpio.%u", (unsigned)pad);
        dk_trace(g_gpio_k[pad], res, "deinit", "");
        g_gpio_dir[pad] = DK_DIR_INPUT;
    }
    dk_session_end();
}

/* ---------------- ADC ---------------- */

void dk_adc_init(uint8_t module, uint8_t channel)
{
    char res[20];
    dk_session_begin();
    if ((module < DK_NADC_MOD) && (channel < DK_NADC_CH)) {
        g_adc_k[module][channel] = 0U;
        (void)snprintf(res, sizeof res, "adc.%u.%u", (unsigned)module, (unsigned)channel);
        dk_trace(0U, res, "init", "");
    }
}

uint16_t dk_adc_read(uint8_t module, uint8_t channel)
{
    char res[20];
    char val[12];
    const char *v;
    long raw = 0;
    if ((module >= DK_NADC_MOD) || (channel >= DK_NADC_CH)) {
        return 0U;
    }
    (void)snprintf(res, sizeof res, "adc.%u.%u", (unsigned)module, (unsigned)channel);
    v = dk_hold(res, "value", g_adc_k[module][channel]);
    if (v != NULL) {
        raw = atol(v);
    }
    if (raw < 0) {
        raw = 0;
    }
    if (raw > 4095) {
        raw = 4095;
    }
    (void)snprintf(val, sizeof val, "%ld", raw);
    dk_trace(g_adc_k[module][channel], res, "read", val);
    g_adc_k[module][channel]++;
    return (uint16_t)raw;
}

void dk_adc_deinit(uint8_t module, uint8_t channel)
{
    (void)module;
    (void)channel;
    dk_session_end();
}

/* ---------------- PIT and STM ---------------- */

void dk_pit_init(uint8_t channel, uint32_t load, uint32_t step_ticks)
{
    dk_session_begin();
    if (channel < DK_NPIT) {
        g_pit_load[channel] = load;
        g_pit_step[channel] = step_ticks;
        g_pit_k[channel] = 0U;
    }
}

uint32_t dk_pit_read(uint8_t channel)
{
    char res[20];
    char val[16];
    uint64_t elapsed;
    uint32_t value;
    if (channel >= DK_NPIT) {
        return 0U;
    }
    elapsed = (uint64_t)g_pit_k[channel] * (uint64_t)g_pit_step[channel];
    value = (uint32_t)((uint64_t)g_pit_load[channel] - (elapsed % ((uint64_t)g_pit_load[channel] + 1U)));
    (void)snprintf(res, sizeof res, "pit.%u", (unsigned)channel);
    (void)snprintf(val, sizeof val, "%lu", (unsigned long)value);
    dk_trace(g_pit_k[channel], res, "read", val);
    g_pit_k[channel]++;
    return value;
}

void dk_pit_deinit(uint8_t channel)
{
    (void)channel;
    dk_session_end();
}

void dk_stm_init(uint8_t module, uint16_t prescaler, uint32_t step_ticks)
{
    dk_session_begin();
    if (module < DK_NSTM) {
        g_stm_pre[module] = (prescaler == 0U) ? 1U : prescaler;
        g_stm_step[module] = step_ticks;
        g_stm_k[module] = 0U;
    }
}

uint32_t dk_stm_read(uint8_t module)
{
    char res[20];
    char val[16];
    uint32_t value;
    if (module >= DK_NSTM) {
        return 0U;
    }
    value = (uint32_t)(((uint64_t)g_stm_k[module] * (uint64_t)g_stm_step[module]) / (uint64_t)g_stm_pre[module]);
    (void)snprintf(res, sizeof res, "stm.%u", (unsigned)module);
    (void)snprintf(val, sizeof val, "%lu", (unsigned long)value);
    dk_trace(g_stm_k[module], res, "read", val);
    g_stm_k[module]++;
    return value;
}

void dk_stm_deinit(uint8_t module)
{
    (void)module;
    dk_session_end();
}

/* ---------------- FlexCAN ---------------- */

void dk_can_init(uint8_t module, uint32_t bit_rate)
{
    char res[20];
    char val[16];
    dk_session_begin();
    if (module < DK_NCAN) {
        g_can_busoff[module] = 0U;
        (void)snprintf(res, sizeof res, "can%u", (unsigned)module);
        (void)snprintf(val, sizeof val, "%lu", (unsigned long)bit_rate);
        dk_trace(0U, res, "init", val);
    }
}

void dk_can_tx_config(uint8_t module, uint8_t mailbox, uint32_t id, uint8_t extended)
{
    if ((module < DK_NCAN) && (mailbox < DK_NMB)) {
        g_can_mb_id[module][mailbox] = id;
        g_can_mb_ext[module][mailbox] = extended;
        g_can_mb_k[module][mailbox] = 0U;
    }
}

uint8_t dk_can_send(uint8_t module, uint8_t mailbox, const uint8_t *data, uint8_t len)
{
    char res[20];
    char val[48];
    char hex[2U * DK_CAN_MAX_DLC + 1U];
    const char *f;
    uint32_t k;
    uint8_t st = DK_OK;
    if ((module >= DK_NCAN) || (mailbox >= DK_NMB)) {
        return DK_ERROR;
    }
    if (len > DK_CAN_MAX_DLC) {
        return DK_ERROR;
    }
    (void)snprintf(res, sizeof res, "can%u.%u", (unsigned)module, (unsigned)mailbox);
    k = g_can_mb_k[module][mailbox];
    f = dk_event(res, "fault", k);
    if (f != NULL) {
        if (strcmp(f, "busoff") == 0) {
            g_can_busoff[module] = 1U;
        } else if (strcmp(f, "busy") == 0) {
            st = DK_BUSY;
        } else {
            st = DK_ERROR;
        }
    }
    if (g_can_busoff[module] != 0U) {
        st = DK_BUS_OFF;
    }
    if (st == DK_OK) {
        dk_hex(hex, sizeof hex, data, len);
        (void)snprintf(val, sizeof val, "%lX%s:%s", (unsigned long)g_can_mb_id[module][mailbox],
                       (g_can_mb_ext[module][mailbox] != 0U) ? "x" : "", hex);
        dk_trace(k, res, "tx", val);
    } else {
        (void)snprintf(val, sizeof val, "%u", (unsigned)st);
        dk_trace(k, res, "txstatus", val);
    }
    g_can_mb_k[module][mailbox]++;
    return st;
}

void dk_can_rx_config(uint8_t module, uint8_t mailbox, uint32_t id, uint32_t mask, uint8_t extended)
{
    if ((module < DK_NCAN) && (mailbox < DK_NMB)) {
        g_can_mb_id[module][mailbox] = id;
        g_can_mb_mask[module][mailbox] = mask;
        g_can_mb_ext[module][mailbox] = extended;
        g_can_mb_k[module][mailbox] = 0U;
    }
}

/* Move due "can<m>,rx,<id>[x]:<hex>" rows into the module receive queue. */
static void dk_can_pull(uint8_t module, uint32_t k)
{
    char res[20];
    const char *v;
    (void)snprintf(res, sizeof res, "can%u", (unsigned)module);
    while ((v = dk_event(res, "rx", k)) != NULL) {
        dk_frame_t fr;
        char *end;
        (void)memset(&fr, 0, sizeof fr);
        fr.id = (uint32_t)strtoul(v, &end, 16);
        if (*end == 'x') {
            fr.ext = 1U;
            end++;
        }
        if (*end == ':') {
            end++;
        }
        fr.len = (uint8_t)dk_unhex(end, fr.data, DK_CAN_MAX_DLC);
        if (g_canq_n[module] < DK_CANQ) {
            g_canq[module][g_canq_n[module]] = fr;
            g_canq_n[module]++;
        } else {
            g_canq_ovf[module] = 1U;
        }
    }
    v = dk_event(res, "fault", k);
    if ((v != NULL) && (strcmp(v, "busoff") == 0)) {
        g_can_busoff[module] = 1U;
    }
}

uint8_t dk_can_receive(uint8_t module, uint8_t mailbox, uint8_t *data, uint8_t *len, uint32_t *id)
{
    char res[20];
    char val[48];
    char hex[2U * DK_CAN_MAX_DLC + 1U];
    uint32_t i;
    uint32_t k;
    uint8_t st = DK_NO_DATA;
    if ((module >= DK_NCAN) || (mailbox >= DK_NMB)) {
        return DK_ERROR;
    }
    k = g_can_mb_k[module][mailbox];
    dk_can_pull(module, k);
    (void)snprintf(res, sizeof res, "can%u.%u", (unsigned)module, (unsigned)mailbox);
    if (g_can_busoff[module] != 0U) {
        st = DK_BUS_OFF;
    } else {
        for (i = 0U; i < g_canq_n[module]; i++) {
            const dk_frame_t *fr = &g_canq[module][i];
            uint32_t m = g_can_mb_mask[module][mailbox];
            if ((fr->ext == g_can_mb_ext[module][mailbox]) && ((fr->id & m) == (g_can_mb_id[module][mailbox] & m))) {
                uint32_t j;
                (void)memset(data, 0, DK_CAN_MAX_DLC);
                (void)memcpy(data, fr->data, fr->len);
                *len = fr->len;
                *id = fr->id;
                for (j = i + 1U; j < g_canq_n[module]; j++) {
                    g_canq[module][j - 1U] = g_canq[module][j];
                }
                g_canq_n[module]--;
                st = DK_OK;
                break;
            }
        }
        if ((st == DK_OK) && (g_canq_ovf[module] != 0U)) {
            g_canq_ovf[module] = 0U;
            st = DK_OVERFLOW;
        }
    }
    if ((st == DK_OK) || (st == DK_OVERFLOW)) {
        dk_hex(hex, sizeof hex, data, *len);
        (void)snprintf(val, sizeof val, "%lX:%s:%u", (unsigned long)*id, hex, (unsigned)st);
        dk_trace(k, res, "rx", val);
    } else if (st != DK_NO_DATA) {
        (void)snprintf(val, sizeof val, "%u", (unsigned)st);
        dk_trace(k, res, "rxstatus", val);
    } else {
        /* No frame: nothing to record. */
    }
    g_can_mb_k[module][mailbox]++;
    return st;
}

void dk_can_deinit(uint8_t module)
{
    if (module < DK_NCAN) {
        g_can_busoff[module] = 0U;
    }
    dk_session_end();
}

/* ---------------- LINFlexD UART ---------------- */

void dk_uart_init(uint8_t instance, uint32_t baud_rate)
{
    char res[20];
    char val[16];
    dk_session_begin();
    if (instance < DK_NUART) {
        (void)snprintf(res, sizeof res, "uart%u", (unsigned)instance);
        (void)snprintf(val, sizeof val, "%lu", (unsigned long)baud_rate);
        dk_trace(0U, res, "init", val);
    }
}

uint8_t dk_uart_write(uint8_t instance, const uint8_t *data, uint8_t len)
{
    char res[20];
    char hex[2U * DK_UART_MAX_LEN + 1U];
    const char *f;
    uint32_t k;
    uint8_t st = DK_OK;
    if ((instance >= DK_NUART) || (len > DK_UART_MAX_LEN)) {
        return DK_ERROR;
    }
    (void)snprintf(res, sizeof res, "uart%u", (unsigned)instance);
    k = g_uart_wk[instance];
    f = dk_event(res, "txfault", k);
    if ((f != NULL) && (strcmp(f, "timeout") == 0)) {
        st = DK_TIMEOUT;
    }
    if (st == DK_OK) {
        if (len > 0U) {
            dk_hex(hex, sizeof hex, data, len);
            dk_trace(k, res, "tx", hex);
        }
    } else {
        dk_trace(k, res, "txstatus", "2");
    }
    g_uart_wk[instance]++;
    return st;
}

uint8_t dk_uart_read(uint8_t instance, uint8_t *data, uint8_t max_len, uint8_t *len)
{
    char res[20];
    char hex[2U * DK_UART_MAX_LEN + 1U];
    const char *v;
    uint32_t k;
    uint32_t n;
    uint8_t st;
    if (instance >= DK_NUART) {
        return DK_ERROR;
    }
    (void)snprintf(res, sizeof res, "uart%u", (unsigned)instance);
    k = g_uart_rk[instance];
    while ((v = dk_event(res, "rx", k)) != NULL) {
        uint8_t tmp[80];
        uint32_t m = dk_unhex(v, tmp, (uint32_t)sizeof tmp);
        uint32_t i;
        for (i = 0U; i < m; i++) {
            if (g_uart_n[instance] < DK_UARTFIFO) {
                g_uart_fifo[instance][g_uart_n[instance]] = tmp[i];
                g_uart_n[instance]++;
            } else {
                g_uart_ovf[instance] = 1U;
            }
        }
    }
    v = dk_event(res, "fault", k);
    if ((v != NULL) && (strcmp(v, "overflow") == 0)) {
        g_uart_ovf[instance] = 1U;
    }
    n = g_uart_n[instance];
    if (n > max_len) {
        n = max_len;
    }
    (void)memset(data, 0, max_len);
    (void)memcpy(data, g_uart_fifo[instance], n);
    (void)memmove(g_uart_fifo[instance], &g_uart_fifo[instance][n], g_uart_n[instance] - n);
    g_uart_n[instance] -= n;
    *len = (uint8_t)n;
    st = (n > 0U) ? DK_OK : DK_NO_DATA;
    if (g_uart_ovf[instance] != 0U) {
        g_uart_ovf[instance] = 0U;
        st = DK_OVERFLOW;
        dk_trace(k, res, "rxstatus", "3");
    }
    if (n > 0U) {
        dk_hex(hex, sizeof hex, data, n);
        dk_trace(k, res, "rx", hex);
    }
    g_uart_rk[instance]++;
    return st;
}

void dk_uart_deinit(uint8_t instance)
{
    if (instance < DK_NUART) {
        g_uart_n[instance] = 0U;
    }
    dk_session_end();
}

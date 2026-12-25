/*
 * Purpose: Deterministic host implementation of dk_hal.h for normal simulation and SIL.
 * Rationale: Inputs come from a dkvec v1 stimulus file and every driver call is written to a
 *            dkvec v1 trace, so S-Function simulation and the host SIL executable produce
 *            comparable traces from the same vectors, with no target register access.
 * Assumptions: One thread; the stimulus file is small enough for the static table.
 * Constraints: Resource read counters restart when dk_host_reset() runs or the file changes.
 * Reference: Req: DP-011, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: SIL-002, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: SIL-002-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: SIL-003-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#include "dk_hal.h"
#include "dk_pins_gen.h"
#include "dk_adc_gen.h"
#include "dk_periph_gen.h"
#include "dk_can_timing.h"
#include "dk_spi_timing.h"
#include "dk_hal_host.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_REC 4096
#define MAX_KEYS 256
#define KEY_LEN 32
#define VAL_LEN 160

typedef struct { uint32_t k; char key[KEY_LEN]; char val[VAL_LEN]; } rec_t;
typedef struct { char key[KEY_LEN]; uint32_t count; } ctr_t;

static rec_t g_rec[MAX_REC];
static uint32_t g_nrec;
static ctr_t g_ctr[MAX_KEYS];
static uint32_t g_nctr;
static int g_loaded;
static char g_stim_path[512];

static uint8_t g_gpio_dir[DK_GPIO_PAD_MAX + 1U];
static uint8_t g_gpio_init[DK_GPIO_PAD_MAX + 1U];
static uint8_t g_gpio_out[DK_GPIO_PAD_MAX + 1U];
static uint8_t g_adc_on[DK_ADC_MODULES];
static uint8_t g_adc_left[DK_ADC_MODULES];
static uint8_t g_can_on[DK_CAN_MODULES];
static uint32_t g_uart_baud;
static uint8_t g_uart_fmt;
static uint32_t g_lin_baud;
static uint8_t g_lin_ccs;
#define DK_HOST_CAN_FILTERS 16U   /* DK_CAN_RX_MBS on the target */
static uint8_t g_can_run[DK_CAN_MODULES];
static uint32_t g_can_rate[DK_CAN_MODULES];
static uint32_t g_can_filt[DK_CAN_MODULES][DK_HOST_CAN_FILTERS][3];
static uint8_t g_can_nfilt[DK_CAN_MODULES];
static uint8_t g_uart_on[DK_UART_INSTANCES];
static uint8_t g_uart_ring[DK_UART_INSTANCES][DK_UART_RING];   /* HW-07-2 receive ring */
static uint16_t g_uart_head[DK_UART_INSTANCES];
static uint16_t g_uart_fill[DK_UART_INSTANCES];
static uint32_t g_pit_period[DK_PIT_CHANNELS];
static uint32_t g_pit_elapsed[DK_PIT_CHANNELS];
static uint32_t g_stm;
static uint8_t g_tsens_on;
static uint32_t g_swt_timeout;
static uint8_t g_rgm_on;
static uint8_t g_edma_on[DK_EDMA_CHANNELS];
static uint8_t g_sent_on[DK_SENT_MODULES][DK_SENT_CHANNELS];
static uint8_t g_sent_count[DK_SENT_MODULES][DK_SENT_CHANNELS];
static uint8_t g_sent_nib[DK_SENT_MODULES][DK_SENT_CHANNELS][6];
static uint32_t g_spi_baud[DK_SPI_MODULES];
static uint8_t g_spi_fmt[DK_SPI_MODULES];
static uint8_t g_lin_on[DK_UART_INSTANCES];
static uint8_t g_etm_on[DK_ETIMER_MODULES][DK_ETIMER_CHANNELS];
static uint32_t g_etm_period[DK_ETIMER_MODULES][DK_ETIMER_CHANNELS];
static uint32_t g_etm_high[DK_ETIMER_MODULES][DK_ETIMER_CHANNELS];
static uint32_t g_pwm_freq[DK_PWM_MODULES][DK_PWM_SUBMODULES];
static uint8_t g_pwm_ch_on[DK_PWM_MODULES][DK_PWM_SUBMODULES];
static uint32_t g_etmpwm_period[DK_ETM_OUTS];   /* eTimer PWM period counts; 0 = off */
static uint32_t g_etmpwm_hz[DK_ETM_OUTS];       /* eTimer PWM frequency */
static uint8_t g_etmpwm_low[DK_ETM_OUTS];       /* eTimer PWM polarity */
static uint16_t g_adc_inj[DK_ADC_MODULES][DK_ADC_CHANNELS];
static uint32_t g_rgm_cause;
static uint8_t g_eirq_edge[DK_EIRQ_MAX + 1U];
static uint8_t g_eirq_level[DK_EIRQ_MAX + 1U];
static uint32_t g_eirq_count[DK_EIRQ_MAX + 1U];

static void trace(const char *kind, const char *key, const char *val)
{
    const char *path = getenv("DK_HOST_TRACE");
    FILE *f;
    if ((path == NULL) || (path[0] == '\0')) { return; }
    f = fopen(path, "a");
    if (f == NULL) { return; }
    { uint32_t n = dk_host_count(key); fprintf(f, "%u,%s:%s,%s\n", (unsigned)((n > 0U) ? (n - 1U) : 0U), kind, key, val); }
    fclose(f);
}

static void load(void)
{
    const char *path = getenv("DK_HOST_STIM");
    FILE *f;
    char line[256];
    if (path == NULL) { path = ""; }
    if (g_loaded && (strcmp(path, g_stim_path) == 0)) { return; }
    /* A new stimulus restarts counters and records only; configured devices stay configured. */
    memset(g_ctr, 0, sizeof(g_ctr)); g_nctr = 0U; g_nrec = 0U;
    strncpy(g_stim_path, path, sizeof(g_stim_path) - 1U);
    g_loaded = 1;
    if (path[0] == '\0') { return; }
    f = fopen(path, "r");
    if (f == NULL) { return; }
    while ((fgets(line, sizeof(line), f) != NULL) && (g_nrec < MAX_REC)) {
        rec_t *r = &g_rec[g_nrec];
        char *c1;
        char *c2;
        if ((line[0] == '#') || (line[0] == '\n')) { continue; }
        c1 = strchr(line, ',');
        if (c1 == NULL) { continue; }
        c2 = strchr(c1 + 1, ',');
        if (c2 == NULL) { continue; }
        *c1 = '\0'; *c2 = '\0';
        r->k = (uint32_t)strtoul(line, NULL, 10);
        strncpy(r->key, c1 + 1, KEY_LEN - 1U);
        strncpy(r->val, c2 + 1, VAL_LEN - 1U);
        r->val[strcspn(r->val, "\r\n")] = '\0';
        g_nrec++;
    }
    fclose(f);
}

static ctr_t *counter(const char *key)
{
    uint32_t i;
    for (i = 0U; i < g_nctr; i++) {
        if (strcmp(g_ctr[i].key, key) == 0) { return &g_ctr[i]; }
    }
    if (g_nctr >= MAX_KEYS) { return NULL; }
    strncpy(g_ctr[g_nctr].key, key, KEY_LEN - 1U);
    g_ctr[g_nctr].count = 0U;
    return &g_ctr[g_nctr++];
}

uint32_t dk_host_count(const char *key)
{
    ctr_t *c = counter(key);
    return (c == NULL) ? 0U : c->count;
}

/* Value of key held at read count k: last record with record.k <= k. */
static const char *lookup(const char *key, uint32_t k)
{
    const char *v = NULL;
    uint32_t best = 0U;
    uint32_t i;
    for (i = 0U; i < g_nrec; i++) {
        if ((strcmp(g_rec[i].key, key) == 0) && (g_rec[i].k <= k) && ((v == NULL) || (g_rec[i].k >= best))) {
            v = g_rec[i].val; best = g_rec[i].k;
        }
    }
    return v;
}

/* Record of key at exactly read count k (one-shot events such as faults). */
static const char *lookup_exact(const char *key, uint32_t k)
{
    uint32_t i;
    for (i = 0U; i < g_nrec; i++) {
        if ((g_rec[i].k == k) && (strcmp(g_rec[i].key, key) == 0)) { return g_rec[i].val; }
    }
    return NULL;
}

/* Reads advance the resource counter; a fault.<key> record at exactly that count overrides the status once. */
static const char *take(const char *key, dk_status_t *fault)
{
    char fkey[KEY_LEN];
    const char *v;
    const char *fv;
    ctr_t *c;
    load();
    c = counter(key);
    if (c == NULL) { *fault = DK_E_DEVICE; return NULL; }
    v = lookup(key, c->count);
    (void)snprintf(fkey, sizeof(fkey), "fault.%s", key);
    fv = lookup_exact(fkey, c->count);
    *fault = (fv == NULL) ? DK_OK : (dk_status_t)strtoul(fv, NULL, 10);
    c->count++;
    return v;
}

static dk_status_t injected(const char *key)
{
    dk_status_t f;
    (void)take(key, &f);
    return f;
}

void dk_host_reset(void)
{
    memset(g_ctr, 0, sizeof(g_ctr)); g_nctr = 0U;
    g_nrec = 0U; g_loaded = 0; g_stim_path[0] = '\0';
    memset(g_gpio_dir, 0xFF, sizeof(g_gpio_dir));
    memset(g_eirq_edge, 0, sizeof(g_eirq_edge));
    g_tsens_on = 0U;
    g_swt_timeout = 0U;
    g_rgm_on = 0U;
    memset(g_edma_on, 0, sizeof(g_edma_on));
    memset(g_sent_on, 0, sizeof(g_sent_on));
    memset(g_sent_nib, 0, sizeof(g_sent_nib));
    memset(g_sent_count, 0, sizeof(g_sent_count));
    memset(g_spi_baud, 0, sizeof(g_spi_baud));
    memset(g_spi_fmt, 0, sizeof(g_spi_fmt));
    memset(g_lin_on, 0, sizeof(g_lin_on));
    memset(g_etm_on, 0, sizeof(g_etm_on));
    memset(g_etm_period, 0, sizeof(g_etm_period));
    memset(g_pwm_freq, 0, sizeof(g_pwm_freq));
    memset(g_etmpwm_period, 0, sizeof(g_etmpwm_period));
    memset(g_pwm_ch_on, 0, sizeof(g_pwm_ch_on));
    memset(g_adc_inj, 0, sizeof(g_adc_inj));
    g_rgm_cause = 0U;
    memset(g_eirq_level, 0, sizeof(g_eirq_level));
    memset(g_eirq_count, 0, sizeof(g_eirq_count));
    memset(g_gpio_init, 0, sizeof(g_gpio_init));
    memset(g_gpio_out, 0, sizeof(g_gpio_out));
    memset(g_adc_on, 0, sizeof(g_adc_on));
    memset(g_adc_left, 0, sizeof(g_adc_left));
    memset(g_can_on, 0, sizeof(g_can_on));
    memset(g_can_run, 0, sizeof(g_can_run));
    memset(g_can_nfilt, 0, sizeof(g_can_nfilt));
    memset(g_uart_on, 0, sizeof(g_uart_on));
    memset(g_uart_head, 0, sizeof(g_uart_head));
    memset(g_uart_fill, 0, sizeof(g_uart_fill));
    g_uart_baud = 0U;
    g_uart_fmt = 0U;
    g_lin_baud = 0U;
    g_lin_ccs = 0U;
    memset(g_pit_period, 0, sizeof(g_pit_period));
    memset(g_pit_elapsed, 0, sizeof(g_pit_elapsed));
    g_stm = 0U;
}

static void hex(const uint8_t *d, uint16_t n, char *out, size_t cap)
{
    uint16_t i;
    out[0] = '\0';
    for (i = 0U; (i < n) && (((size_t)i * 2U + 3U) < cap); i++) {
        (void)snprintf(&out[i * 2U], 3U, "%02X", d[i]);
    }
}

static uint16_t unhex(const char *s, uint8_t *d, uint16_t max)
{
    uint16_t n = 0U;
    while ((s[0] != '\0') && (s[1] != '\0') && (n < max)) {
        char b[3] = { s[0], s[1], '\0' };
        d[n++] = (uint8_t)strtoul(b, NULL, 16);
        s += 2;
    }
    return n;
}

dk_status_t dk_gpio_init(uint16_t pad, dk_dir_t dir, dk_pull_t pull, uint8_t init_level)
{
    char key[KEY_LEN];
    char val[16];
    if ((pad > DK_GPIO_PAD_MAX) || (pull > DK_PULL_DOWN) || (dir > DK_DIR_OUT)) { return DK_E_PARAM; }
    load();
    g_gpio_dir[pad] = (uint8_t)dir;
    g_gpio_init[pad] = (uint8_t)(init_level != 0U);
    g_gpio_out[pad] = g_gpio_init[pad];
    (void)snprintf(key, sizeof(key), "gpio.%u.init", (unsigned)pad);
    (void)snprintf(val, sizeof(val), "%u%u%u", (unsigned)dir, (unsigned)pull, (unsigned)g_gpio_out[pad]);
    trace("w", key, val);
    return DK_OK;
}

dk_status_t dk_gpio_write(uint16_t pad, uint8_t level)
{
    char key[KEY_LEN];
    dk_status_t f;
    if (pad > DK_GPIO_PAD_MAX) { return DK_E_PARAM; }
    if (g_gpio_dir[pad] != (uint8_t)DK_DIR_OUT) { return DK_E_DIR; }
    (void)snprintf(key, sizeof(key), "gpio.%u", (unsigned)pad);
    f = injected(key);
    if (f != DK_OK) { return f; }
    g_gpio_out[pad] = (uint8_t)(level != 0U);
    trace("w", key, (g_gpio_out[pad] != 0U) ? "1" : "0");
    return DK_OK;
}

dk_status_t dk_gpio_read(uint16_t pad, uint8_t *level)
{
    char key[KEY_LEN];
    dk_status_t f;
    const char *v;
    if ((pad > DK_GPIO_PAD_MAX) || (level == NULL)) { return DK_E_PARAM; }
    if (g_gpio_dir[pad] == 0xFFU) { return DK_E_DIR; }
    (void)snprintf(key, sizeof(key), "gpio.%u", (unsigned)pad);
    v = take(key, &f);
    if (f != DK_OK) { return f; }
    if (g_gpio_dir[pad] == (uint8_t)DK_DIR_OUT) {
        *level = g_gpio_out[pad];
    } else {
        *level = (v == NULL) ? 0U : (uint8_t)(strtoul(v, NULL, 10) != 0UL);
    }
    trace("r", key, (*level != 0U) ? "1" : "0");
    return DK_OK;
}

/*
 * Purpose: Host model of ADC setup with the ADC Config block's settings.
 * Rationale: The target's checks apply, so a configuration that simulates also builds; clock and
 *            sample phase change only timing, which the host does not model, and left alignment
 *            shifts the 12-bit stimulus code into bits 15:4 as the target's WLSIDE does (HW-03-2).
 * Reference: Req: HW-03-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
dk_status_t dk_adc_init(uint8_t module, const dk_adc_cfg_t *cfg)
{
    if ((module >= DK_ADC_MODULES) || (cfg == NULL)) { return DK_E_PARAM; }
    if ((cfg->clock > DK_ADC_CLK_40MHZ) || (cfg->sample < DK_ADC_SAMPLE_MIN) || (cfg->align > DK_ADC_ALIGN_LEFT)) { return DK_E_PARAM; }
    if (g_adc_on[module] != 0U) { return DK_OK; }
    g_adc_left[module] = (uint8_t)(cfg->align == DK_ADC_ALIGN_LEFT);
    g_adc_on[module] = 1U;
    return DK_OK;
}

static uint16_t adc_aligned(uint8_t module, unsigned long x)
{
    uint16_t code = (uint16_t)((x > 4095UL) ? 4095UL : x);
    return (g_adc_left[module] != 0U) ? (uint16_t)(code << 4) : code;
}

/* Same channel rule as the target (RM Table 35-1 via dk_adc_gen.h); there is no pad to switch. */
dk_status_t dk_adc_channel_init(uint8_t module, uint8_t channel)
{
    if ((module >= DK_ADC_MODULES) || (channel >= DK_ADC_CHANNELS)) { return DK_E_PARAM; }
    return (k_adc_pad[module][channel] == DK_ADC_PAD_NONE) ? DK_E_PARAM : DK_OK;
}

dk_status_t dk_adc_read(uint8_t module, uint8_t channel, uint16_t *raw)
{
    char key[KEY_LEN];
    char val[8];
    dk_status_t f;
    const char *v;
    unsigned long x;
    if ((module >= DK_ADC_MODULES) || (channel >= DK_ADC_CHANNELS) || (raw == NULL)) { return DK_E_PARAM; }
    if (g_adc_on[module] == 0U) { return DK_E_DEVICE; }
    (void)snprintf(key, sizeof(key), "adc.%u.%u", (unsigned)module, (unsigned)channel);
    v = take(key, &f);
    if (f != DK_OK) { return f; }
    x = (v == NULL) ? 0UL : strtoul(v, NULL, 10);
    *raw = adc_aligned(module, x);
    (void)snprintf(val, sizeof(val), "%u", (unsigned)*raw);
    trace("r", key, val);
    return DK_OK;
}

dk_status_t dk_pit_init(uint8_t channel, uint32_t period_ticks)
{
    if ((channel == DK_PIT_CH_TICK) || (channel >= DK_PIT_CHANNELS) || (period_ticks == 0U)) { return DK_E_PARAM; }
    g_pit_period[channel] = period_ticks;
    g_pit_elapsed[channel] = 0U;
    return DK_OK;
}

/* Host time model: each read advances the counter by one period (one sample hit). */
dk_status_t dk_pit_read(uint8_t channel, uint32_t *elapsed)
{
    if ((channel >= DK_PIT_CHANNELS) || (elapsed == NULL)) { return DK_E_PARAM; }
    if (g_pit_period[channel] == 0U) { return DK_E_DEVICE; }
    *elapsed = g_pit_elapsed[channel];
    g_pit_elapsed[channel] += g_pit_period[channel];
    return DK_OK;
}

dk_status_t dk_stm_init(void) { g_stm = 0U; return DK_OK; }

dk_status_t dk_stm_read(uint32_t *count)
{
    dk_status_t f;
    const char *v;
    if (count == NULL) { return DK_E_PARAM; }
    v = take("stm", &f);
    if (f != DK_OK) { return f; }
    if (v != NULL) { g_stm = (uint32_t)strtoul(v, NULL, 10); }
    *count = g_stm;
    g_stm++;
    return DK_OK;
}

/* Same bit-rate rule (dk_can_timing.h), one rate per module and Freeze-only filters as the target. */
dk_status_t dk_can_init(uint8_t module, uint32_t bitrate)
{
    if ((module >= DK_CAN_MODULES) || (dk_can_bit_timing(bitrate, NULL) != 0)) { return DK_E_PARAM; }
    if (g_can_on[module] != 0U) { return (g_can_rate[module] == bitrate) ? DK_OK : DK_E_PARAM; }
    g_can_on[module] = 1U;
    g_can_run[module] = 0U;
    g_can_rate[module] = bitrate;
    g_can_nfilt[module] = 0U;
    return DK_OK;
}

static int can_has_filter(uint8_t module, uint32_t id, uint32_t mask, uint8_t ext)
{
    uint8_t i;
    for (i = 0U; i < g_can_nfilt[module]; i++) {
        if ((g_can_filt[module][i][0] == id) && (g_can_filt[module][i][1] == mask) && (g_can_filt[module][i][2] == ext)) { return 1; }
    }
    return 0;
}

dk_status_t dk_can_rx_filter(uint8_t module, uint32_t id, uint32_t mask, uint8_t extended)
{
    uint32_t idmax = (extended != 0U) ? 0x1FFFFFFFU : 0x7FFU;
    if ((module >= DK_CAN_MODULES) || (id > idmax) || (mask > idmax)) { return DK_E_PARAM; }
    if (g_can_on[module] == 0U) { return DK_E_DEVICE; }
    if (can_has_filter(module, id, mask, extended) != 0) { return DK_OK; }
    if ((g_can_run[module] != 0U) || (g_can_nfilt[module] >= DK_HOST_CAN_FILTERS)) { return DK_E_BUSY; }
    g_can_filt[module][g_can_nfilt[module]][0] = id;
    g_can_filt[module][g_can_nfilt[module]][1] = mask;
    g_can_filt[module][g_can_nfilt[module]][2] = extended;
    g_can_nfilt[module]++;
    return DK_OK;
}

dk_status_t dk_can_tx(uint8_t module, uint32_t id, uint8_t extended, uint8_t dlc, const uint8_t data[8])
{
    char key[KEY_LEN];
    char val[40];
    char h[20];
    dk_status_t f;
    uint32_t idmax = (extended != 0U) ? 0x1FFFFFFFU : 0x7FFU;
    if ((module >= DK_CAN_MODULES) || (dlc > 8U) || (id > idmax) || (data == NULL)) { return DK_E_PARAM; }
    if (g_can_on[module] == 0U) { return DK_E_DEVICE; }
    g_can_run[module] = 1U;
    (void)snprintf(key, sizeof(key), "can.%u.tx", (unsigned)module);
    f = injected(key);
    if (f != DK_OK) { return f; }
    hex(data, dlc, h, sizeof(h));
    (void)snprintf(val, sizeof(val), "%lX:%u:%s", (unsigned long)id, (unsigned)extended, h);
    trace("w", key, val);
    return DK_OK;
}

/* Stimulus value for can.<m>.rx is "<hexid>:<hexdata>"; a frame is fresh on the read where its record starts. */
dk_status_t dk_can_rx(uint8_t module, uint32_t id, uint32_t mask, uint8_t extended, uint8_t data[8], uint8_t *dlc, uint8_t *fresh)
{
    char key[KEY_LEN];
    char val[8];
    dk_status_t f;
    const char *v;
    uint32_t k;
    uint32_t i;
    if ((module >= DK_CAN_MODULES) || (data == NULL) || (dlc == NULL) || (fresh == NULL)) { return DK_E_PARAM; }
    if (g_can_on[module] == 0U) { return DK_E_DEVICE; }
    f = dk_can_rx_filter(module, id, mask, extended);
    if (f != DK_OK) { return f; }
    g_can_run[module] = 1U;
    (void)snprintf(key, sizeof(key), "can.%u.rx", (unsigned)module);
    load();
    k = dk_host_count(key);
    v = take(key, &f);
    *fresh = 0U;
    if (f != DK_OK) { return f; }
    for (i = 0U; (v != NULL) && (i < g_nrec); i++) {
        if ((g_rec[i].k == k) && (strcmp(g_rec[i].key, key) == 0)) {
            char *colon = NULL;
            uint32_t rid = (uint32_t)strtoul(v, &colon, 16);
            if (((rid & mask) == (id & mask)) && (colon != NULL) && (*colon == ':')) {
                memset(data, 0, 8U);
                *dlc = (uint8_t)unhex(colon + 1, data, 8U);
                *fresh = 1U;
            }
        }
    }
    (void)snprintf(val, sizeof(val), "%u", (unsigned)*fresh);
    trace("r", key, val);
    return DK_OK;
}

dk_status_t dk_uart_init(uint8_t instance, uint32_t baud, uint8_t format)
{
    /* Same rules as the target: LINFlexD_1 only, one baud and format per instance (HW-07-1). */
    if ((instance != DK_UART_INSTANCE) || (baud < 1200U) || (baud > 2000000U) ||
        ((format & 3U) > DK_UART_PARITY_ODD) || ((format & 0xF0U) != 0U)) { return DK_E_PARAM; }
    if (g_uart_on[instance] != 0U) { return ((g_uart_baud == baud) && (g_uart_fmt == format)) ? DK_OK : DK_E_PARAM; }
    g_uart_baud = baud;
    g_uart_fmt = format;
    g_uart_on[instance] = 1U;
    return DK_OK;
}

dk_status_t dk_uart_tx(uint8_t instance, const uint8_t *data, uint16_t len, uint16_t *sent)
{
    char key[KEY_LEN];
    char h[DK_UART_BUF * 2U + 1U];
    dk_status_t f;
    if ((instance >= DK_UART_INSTANCES) || (data == NULL) || (sent == NULL) || (len > DK_UART_BUF)) { return DK_E_PARAM; }
    if (g_uart_on[instance] == 0U) { return DK_E_DEVICE; }
    (void)snprintf(key, sizeof(key), "uart.%u.tx", (unsigned)instance);
    *sent = 0U;
    f = injected(key);
    if (f != DK_OK) { return f; }
    hex(data, len, h, sizeof(h));
    trace("w", key, h);
    *sent = len;
    return DK_OK;
}

/*
 * Purpose: Host model of interrupt-driven UART receive: the bytes of stimulus record
 *          uart.<n>.rx at read count k arrive before read k into a ring of DK_UART_RING bytes,
 *          and each read returns up to max of them, keeping the rest for the next read.
 * Rationale: Matches the target ring (dk_hal_mpc5744p.c): a read never loses bytes because max
 *            is small, and a full ring drops the newest bytes and reports DK_E_OVERFLOW once
 *            while still returning what it holds.
 * Reference: Req: HW-07-2, reqs/srs/SRS-002_hardware_capability.sdoc
 */
dk_status_t dk_uart_rx(uint8_t instance, uint8_t *buf, uint16_t max, uint16_t *count)
{
    char key[KEY_LEN];
    char val[8];
    uint8_t in[VAL_LEN / 2U];
    dk_status_t f;
    dk_status_t st = DK_OK;
    const char *v;
    uint32_t k;
    uint32_t i;
    if ((instance >= DK_UART_INSTANCES) || (buf == NULL) || (count == NULL)) { return DK_E_PARAM; }
    if (g_uart_on[instance] == 0U) { return DK_E_DEVICE; }
    (void)snprintf(key, sizeof(key), "uart.%u.rx", (unsigned)instance);
    load();
    k = dk_host_count(key);
    v = take(key, &f);
    *count = 0U;
    if (f != DK_OK) { return f; }
    for (i = 0U; (v != NULL) && (i < g_nrec); i++) {
        if ((g_rec[i].k == k) && (strcmp(g_rec[i].key, key) == 0)) {
            uint16_t n = unhex(v, in, (uint16_t)sizeof(in));
            uint16_t j;
            for (j = 0U; j < n; j++) {
                if (g_uart_fill[instance] >= DK_UART_RING) { st = DK_E_OVERFLOW; break; }
                g_uart_ring[instance][(g_uart_head[instance] + g_uart_fill[instance]) % DK_UART_RING] = in[j];
                g_uart_fill[instance]++;
            }
        }
    }
    while ((g_uart_fill[instance] > 0U) && (*count < max)) {
        buf[(*count)++] = g_uart_ring[instance][g_uart_head[instance]];
        g_uart_head[instance] = (uint16_t)((g_uart_head[instance] + 1U) % DK_UART_RING);
        g_uart_fill[instance]--;
    }
    (void)snprintf(val, sizeof(val), "%u", (unsigned)*count);
    trace("r", key, val);
    return st;
}

/*
 * Purpose: Host model of the SIUL2 external interrupt edge counter.
 * Rationale: Stimulus key eirq.<n> gives the pin level per step; edges are derived from level changes
 *            with the configured polarity, so the model counts what the latched hardware flag would
 *            (one edge at most per step) and keeps sim and SIL equal (DP-011).
 * Reference: Req: DP-011, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
dk_status_t dk_eirq_init(uint8_t eirq, uint8_t edge, uint8_t pull)
{
    if ((eirq > DK_EIRQ_MAX) || (edge < 1U) || (edge > 3U) || (pull > DK_PULL_DOWN)) { return DK_E_PARAM; }
    if (k_eirq_route[eirq].pad == DK_ROUTE_NONE) { return DK_E_PARAM; }   /* same rule as the target */
    g_eirq_edge[eirq] = edge;
    g_eirq_level[eirq] = 0U;
    g_eirq_count[eirq] = 0U;
    return DK_OK;
}

dk_status_t dk_eirq_read(uint8_t eirq, uint32_t *count)
{
    char key[KEY_LEN];
    char val[12];
    dk_status_t f;
    const char *v;
    uint8_t lv;
    if ((eirq > DK_EIRQ_MAX) || (count == NULL)) { return DK_E_PARAM; }
    if (g_eirq_edge[eirq] == 0U) { return DK_E_DEVICE; }
    (void)snprintf(key, sizeof(key), "eirq.%u", (unsigned)eirq);
    v = take(key, &f);
    if (f != DK_OK) { return f; }
    lv = (uint8_t)((v != NULL) && (strtoul(v, NULL, 10) != 0UL));
    if ((lv > g_eirq_level[eirq]) && ((g_eirq_edge[eirq] & 1U) != 0U)) { g_eirq_count[eirq]++; }
    if ((lv < g_eirq_level[eirq]) && ((g_eirq_edge[eirq] & 2U) != 0U)) { g_eirq_count[eirq]++; }
    g_eirq_level[eirq] = lv;
    *count = g_eirq_count[eirq];
    (void)snprintf(val, sizeof(val), "%lu", (unsigned long)*count);
    trace("r", key, val);
    return DK_OK;
}

/*
 * Purpose: Host model of the on-chip temperature sensor.
 * Rationale: Stimulus key tsens.0 gives degrees Celsius per step, held until the next record; with no
 *            stimulus the model reads 25.0. The value is clamped to the sensor range -40..150.
 * Reference: Req: HW-10, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
dk_status_t dk_tsens_init(const dk_adc_cfg_t *adc0)
{
    dk_status_t s = dk_adc_init(0U, adc0);   /* ADC_0 checks as on the target */
    if (s != DK_OK) { return s; }
    g_tsens_on = 1U;
    return DK_OK;
}

dk_status_t dk_tsens_read(float *degc)
{
    char val[16];
    dk_status_t f;
    const char *v;
    double t;
    if (degc == NULL) { return DK_E_PARAM; }
    if (g_tsens_on == 0U) { return DK_E_DEVICE; }
    v = take("tsens.0", &f);
    if (f != DK_OK) { return f; }
    t = (v == NULL) ? 25.0 : strtod(v, NULL);
    t = (t < -40.0) ? -40.0 : ((t > 150.0) ? 150.0 : t);
    *degc = (float)t;
    (void)snprintf(val, sizeof(val), "%.2f", t);
    trace("r", "tsens.0", val);
    return DK_OK;
}

/*
 * Purpose: Host model of the SWT watchdog.
 * Rationale: The host has no time base, so the model records every service as w:swt.0 in the trace,
 *            which SIL comparison checks against simulation, and reports an expiry only when the
 *            stimulus injects fault.swt.0 (DP-011).
 * Reference: Req: HW-13, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
dk_status_t dk_swt_init(uint32_t timeout_ms)
{
    char val[12];
    if ((timeout_ms < 1U) || (timeout_ms > 10000U)) { return DK_E_PARAM; }
    g_swt_timeout = timeout_ms;
    (void)snprintf(val, sizeof(val), "%lu", (unsigned long)timeout_ms);
    trace("w", "swt.0.init", val);
    return DK_OK;
}

dk_status_t dk_swt_service(uint8_t kick)
{
    dk_status_t f;
    if (g_swt_timeout == 0U) { return DK_E_DEVICE; }
    (void)take("swt.0", &f);
    if (f != DK_OK) { return f; }
    if (kick != 0U) { trace("w", "swt.0", "1"); }
    return DK_OK;
}

/*
 * Purpose: Host model of the reset cause.
 * Rationale: Captured once at init from stimulus rgm.0 (hex) at k=0, like the hardware latch; with no
 *            stimulus it reads 0 (power-on, no flags).
 * Reference: Req: HW-12, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
dk_status_t dk_rgm_init(void)
{
    dk_status_t f;
    const char *v = take("rgm.0", &f);
    if (f != DK_OK) { return f; }
    g_rgm_cause = (v == NULL) ? 0U : (uint32_t)strtoul(v, NULL, 16);
    g_rgm_on = 1U;
    return DK_OK;
}

dk_status_t dk_rgm_cause(uint32_t *cause)
{
    char val[12];
    if (cause == NULL) { return DK_E_PARAM; }
    if (g_rgm_on == 0U) { return DK_E_DEVICE; }
    *cause = g_rgm_cause;
    (void)snprintf(val, sizeof(val), "%08lX", (unsigned long)g_rgm_cause);
    trace("r", "rgm.0", val);
    return DK_OK;
}

/*
 * Purpose: Host model of an ADC injected conversion.
 * Rationale: Only triggered steps consume stimulus adc.<m>.<c>.inj, so the k index counts conversions,
 *            as on the target; untriggered steps hold the last result with fresh = 0 (DP-011).
 * Reference: Req: HW-03, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
dk_status_t dk_adc_inject(uint8_t module, uint8_t channel, uint8_t trigger, uint16_t *raw, uint8_t *fresh)
{
    char key[KEY_LEN];
    char val[8];
    dk_status_t f;
    const char *v;
    unsigned long x;
    if ((module >= DK_ADC_MODULES) || (channel >= DK_ADC_CHANNELS) || (raw == NULL) || (fresh == NULL)) { return DK_E_PARAM; }
    if (g_adc_on[module] == 0U) { return DK_E_DEVICE; }
    *fresh = 0U;
    if (trigger != 0U) {
        (void)snprintf(key, sizeof(key), "adc.%u.%u.inj", (unsigned)module, (unsigned)channel);
        v = take(key, &f);
        if (f != DK_OK) { *raw = g_adc_inj[module][channel]; return f; }
        x = (v == NULL) ? 0UL : strtoul(v, NULL, 10);
        g_adc_inj[module][channel] = adc_aligned(module, x);
        *fresh = 1U;
        (void)snprintf(val, sizeof(val), "%u", (unsigned)g_adc_inj[module][channel]);
        trace("r", key, val);
    }
    *raw = g_adc_inj[module][channel];
    return DK_OK;
}

/*
 * Purpose: Host model of an eTimer PWM output (HW-05-2).
 * Rationale: Traces the applied duty as w:etmpwm.<m>.<c> after the target's clamp, quantized to the
 *            target's period counts, and the start as w:etmpwm.<m>.<c>.init; fault.etmpwm.<m>.<c>
 *            injects a status (DP-011). Range checks match the target.
 * Reference: Req: HW-05-2, plans/20261223_025308_vendor-example-coder-remakes.md
 */
dk_status_t dk_etimer_pwm_init(uint8_t out, uint32_t frequency_hz, uint8_t active_low)
{
    char key[KEY_LEN];
    char val[12];
    uint32_t counts = 0UL;
    uint8_t n;
    if ((out >= DK_ETM_OUTS) || (frequency_hz < DK_ETM_PWM_MIN_HZ) || (frequency_hz > DK_ETM_PWM_MAX_HZ) ||
        (active_low > 1U)) { return DK_E_PARAM; }
    for (n = 0U; n < 8U; n++) {
        counts = ((160000000UL >> n) + (frequency_hz / 2UL)) / frequency_hz;
        if (counts <= 0xFFFFUL) { break; }
    }
    /* Below 20 Hz the target uses a spare channel as a 32-bit low word; host keeps the full count. */
    if ((n == 8U) && (frequency_hz < 20UL)) {
        counts = (160000000UL + (frequency_hz / 2UL)) / frequency_hz;
        n = 0U;
    }
    if ((counts < 2UL) || ((n == 8U) && (counts > 0xFFFFUL))) { return DK_E_PARAM; }
    g_etmpwm_period[out] = counts;
    g_etmpwm_hz[out] = frequency_hz;
    g_etmpwm_low[out] = active_low;
    (void)snprintf(key, sizeof(key), "etmpwm.%u.%u.init", (unsigned)k_etm_out[out].module, (unsigned)k_etm_out[out].channel);
    (void)snprintf(val, sizeof(val), "%lu", (unsigned long)frequency_hz);
    trace("w", key, val);
    return DK_OK;
}

/*
 * Purpose: Host model of the run-time eTimer PWM frequency (IRS012 compare_hz); traces the new
 *          frequency as a fresh .init record, as the target sets the output up again.
 * Reference: Req: IRS012, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
 */
dk_status_t dk_etimer_pwm_set_freq(uint8_t out, uint32_t frequency_hz)
{
    if (out >= DK_ETM_OUTS) { return DK_E_PARAM; }
    if (g_etmpwm_period[out] == 0UL) { return DK_E_DEVICE; }
    if (frequency_hz == g_etmpwm_hz[out]) { return DK_OK; }
    return dk_etimer_pwm_init(out, frequency_hz, g_etmpwm_low[out]);
}

dk_status_t dk_etimer_pwm_set(uint8_t out, float duty)
{
    char key[KEY_LEN];
    char val[16];
    dk_status_t f;
    double d = (double)duty;
    uint32_t p;
    uint32_t high;
    if ((out >= DK_ETM_OUTS) || (d != d)) { return DK_E_PARAM; }
    p = g_etmpwm_period[out];
    if (p == 0UL) { return DK_E_DEVICE; }
    (void)snprintf(key, sizeof(key), "etmpwm.%u.%u", (unsigned)k_etm_out[out].module, (unsigned)k_etm_out[out].channel);
    (void)take(key, &f);
    if (f != DK_OK) { return f; }
    d = (d < 0.0) ? 0.0 : ((d > 1.0) ? 1.0 : d);
    high = (uint32_t)(((float)d * (float)p) + 0.5f);
    if (high > p) { high = p; }
    (void)snprintf(val, sizeof(val), "%.4f", (double)high / (double)p);
    trace("w", key, val);
    return DK_OK;
}

/*
 * Purpose: Host model of a FlexPWM output, channel A or B, with run-time frequency.
 * Rationale: The observable result is the duty applied each step, so the model traces it as
 *            w:pwm.<m>.<s> (channel A) or w:pwm.<m>.<s>.b (channel B) after the same clamp and
 *            1/10000 quantization SIL comparison expects, and a retune as w:pwm.<m>.<s>.freq;
 *            fault.pwm.<m>.<s> injects a status (DP-011). Pad, range and shared-counter checks
 *            match the target.
 * Reference: Req: HW-04-2, plans/20261223_011024_xcptest-example-tunable-flexpwm.md
 */
static uint8_t pwm_freq_ok(uint32_t frequency_hz)
{
    return (uint8_t)((frequency_hz >= 20U) && (frequency_hz <= 1000000U));   /* target: 16-bit period, PRSC <= 7 */
}

static uint8_t pwm_pad_ok(uint8_t module, uint8_t submodule, uint8_t channel, uint16_t pad)
{
    uint32_t i;
    if (pad == DK_PAD_NONE) { return 1U; }
    for (i = 0U; i < DK_PWM_ROUTES; i++) {
        if ((k_pwm_route[i].pad == pad) && (k_pwm_route[i].module == module) &&
            (k_pwm_route[i].submodule == submodule) && (k_pwm_route[i].channel == channel)) { return 1U; }
    }
    return 0U;
}

dk_status_t dk_pwm_init(uint8_t module, uint8_t submodule, uint8_t channel, uint16_t pad, uint32_t frequency_hz)
{
    char key[KEY_LEN];
    char val[12];
    if ((module >= DK_PWM_MODULES) || (submodule >= DK_PWM_SUBMODULES) || (channel >= DK_PWM_CHANNELS)) { return DK_E_PARAM; }
    if ((pwm_freq_ok(frequency_hz) == 0U) || (pwm_pad_ok(module, submodule, channel, pad) == 0U)) { return DK_E_PARAM; }
    if ((g_pwm_freq[module][submodule] != 0U) && (g_pwm_freq[module][submodule] != frequency_hz)) { return DK_E_PARAM; }
    g_pwm_freq[module][submodule] = frequency_hz;
    g_pwm_ch_on[module][submodule] |= (uint8_t)(1U << channel);
    (void)snprintf(key, sizeof(key), "pwm.%u.%u%s.init", (unsigned)module, (unsigned)submodule, (channel == 0U) ? "" : ".b");
    (void)snprintf(val, sizeof(val), "%lu", (unsigned long)frequency_hz);
    trace("w", key, val);
    return DK_OK;
}

dk_status_t dk_pwm_set(uint8_t module, uint8_t submodule, uint8_t channel, float duty)
{
    char key[KEY_LEN];
    char val[12];
    dk_status_t f;
    double d = (double)duty;
    if ((module >= DK_PWM_MODULES) || (submodule >= DK_PWM_SUBMODULES) || (channel >= DK_PWM_CHANNELS) || (d != d)) { return DK_E_PARAM; }
    if ((g_pwm_ch_on[module][submodule] & (uint8_t)(1U << channel)) == 0U) { return DK_E_DEVICE; }
    (void)snprintf(key, sizeof(key), "pwm.%u.%u", (unsigned)module, (unsigned)submodule);
    (void)take(key, &f);
    if (f != DK_OK) { return f; }
    d = (d < 0.0) ? 0.0 : ((d > 1.0) ? 1.0 : d);
    (void)snprintf(key, sizeof(key), "pwm.%u.%u%s", (unsigned)module, (unsigned)submodule, (channel == 0U) ? "" : ".b");
    (void)snprintf(val, sizeof(val), "%.4f", d);
    trace("w", key, val);
    return DK_OK;
}

dk_status_t dk_pwm_set_freq(uint8_t module, uint8_t submodule, uint32_t frequency_hz)
{
    char key[KEY_LEN];
    char val[12];
    if ((module >= DK_PWM_MODULES) || (submodule >= DK_PWM_SUBMODULES)) { return DK_E_PARAM; }
    if (g_pwm_freq[module][submodule] == 0U) { return DK_E_DEVICE; }
    if (pwm_freq_ok(frequency_hz) == 0U) { return DK_E_PARAM; }
    if (g_pwm_freq[module][submodule] == frequency_hz) { return DK_OK; }
    g_pwm_freq[module][submodule] = frequency_hz;
    (void)snprintf(key, sizeof(key), "pwm.%u.%u.freq", (unsigned)module, (unsigned)submodule);
    (void)snprintf(val, sizeof(val), "%lu", (unsigned long)frequency_hz);
    trace("w", key, val);
    return DK_OK;
}

/*
 * Purpose: Host model of eTimer period capture.
 * Rationale: Stimulus etimer.<m>.<c> is the period captured in that step; 0 or no record means no
 *            new capture, so the last period is held with fresh = 0, as on the target (DP-011).
 * Reference: Req: HW-05, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
dk_status_t dk_etimer_capture_init(uint8_t module, uint8_t channel, uint16_t pad, uint8_t prescale, uint8_t edge)
{
    uint8_t i;
    uint8_t ok = 0U;
    if ((module >= DK_ETIMER_MODULES) || (channel >= DK_ETIMER_CHANNELS) || (prescale > 7U) ||
        (edge > DK_ETM_EDGE_FALLING)) { return DK_E_PARAM; }
    for (i = 0U; i < DK_ETM_PADS; i++) {           /* same pad rule as the target */
        if ((pad != DK_ROUTE_NONE) && (k_etm_in[module][channel][i].pad == pad)) { ok = 1U; }
    }
    if (ok == 0U) { return DK_E_PARAM; }
    g_etm_on[module][channel] = 1U;
    g_etm_period[module][channel] = 0U;
    g_etm_high[module][channel] = 0U;
    return DK_OK;
}

dk_status_t dk_etimer_capture_read(uint8_t module, uint8_t channel, uint32_t *period, uint8_t *fresh)
{
    uint32_t high;
    return dk_etimer_capture_read_duty(module, channel, period, &high, fresh);
}

/*
 * Purpose: Host model of period and pulse width capture. A stimulus "etimer.<m>.<c>" value
 *          "period" or "period,high" sets both; without a high value the width is held.
 * Reference: Req: IRS011, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
 */
dk_status_t dk_etimer_capture_read_duty(uint8_t module, uint8_t channel, uint32_t *period, uint32_t *high, uint8_t *fresh)
{
    char *end = NULL;
    char key[KEY_LEN];
    char val[12];
    dk_status_t f;
    const char *v;
    unsigned long x;
    if ((module >= DK_ETIMER_MODULES) || (channel >= DK_ETIMER_CHANNELS) || (period == NULL) || (fresh == NULL) ||
        (high == NULL)) { return DK_E_PARAM; }
    if (g_etm_on[module][channel] == 0U) { return DK_E_DEVICE; }
    *fresh = 0U;
    *high = g_etm_high[module][channel];
    (void)snprintf(key, sizeof(key), "etimer.%u.%u", (unsigned)module, (unsigned)channel);
    v = take(key, &f);
    if (f != DK_OK) { *period = g_etm_period[module][channel]; return f; }
    x = (v == NULL) ? 0UL : strtoul(v, &end, 10);
    if (x != 0UL) {
        g_etm_period[module][channel] = (uint32_t)x;
        if ((end != NULL) && (*end == ',')) { g_etm_high[module][channel] = (uint32_t)strtoul(end + 1, NULL, 10); }
        *high = g_etm_high[module][channel];
        *fresh = 1U;
    }
    *period = g_etm_period[module][channel];
    (void)snprintf(val, sizeof(val), "%lu", (unsigned long)*period);
    trace("r", key, val);
    return DK_OK;
}

/*
 * Purpose: Host model of the FlexCAN error state.
 * Rationale: Stimulus can.<m>.err is "TEC:REC" with counts as the controller would hold them; a TEC
 *            of 256 or more means bus-off, and both outputs saturate at 255 (ISO 11898-1 rules).
 * Reference: Req: HW-06, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
dk_status_t dk_can_status(uint8_t module, uint8_t *tec, uint8_t *rec, uint8_t *bus_off)
{
    char key[KEY_LEN];
    char val[24];
    dk_status_t f;
    const char *v;
    char *end = NULL;
    unsigned long t = 0UL;
    unsigned long r = 0UL;
    if ((module >= DK_CAN_MODULES) || (tec == NULL) || (rec == NULL) || (bus_off == NULL)) { return DK_E_PARAM; }
    if (g_can_on[module] == 0U) { return DK_E_DEVICE; }
    (void)snprintf(key, sizeof(key), "can.%u.err", (unsigned)module);
    v = take(key, &f);
    if (f != DK_OK) { return f; }
    if (v != NULL) {
        t = strtoul(v, &end, 10);
        if ((end != NULL) && (*end == ':')) { r = strtoul(end + 1, NULL, 10); }
    }
    *bus_off = (uint8_t)(t >= 256UL);
    *tec = (uint8_t)((t > 255UL) ? 255UL : t);
    *rec = (uint8_t)((r > 255UL) ? 255UL : r);
    (void)snprintf(val, sizeof(val), "%u:%u:%u", (unsigned)*tec, (unsigned)*rec, (unsigned)*bus_off);
    trace("r", key, val);
    return DK_OK;
}

/*
 * Purpose: Host model of a LIN master frame.
 * Rationale: Published frames are traced as w:lin.<i>.<id> with the data in hex; subscribed frames
 *            take their response from stimulus lin.<i>.<id> (16 hex digits), and a missing response
 *            is a timeout, as when no slave answers (DP-011).
 * Reference: Req: HW-07, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
dk_status_t dk_lin_init(uint8_t instance, uint32_t baud, uint8_t classic)
{
    /* LINFlexD_0 only, one baud and checksum type, as on the target (HW-07-1). */
    uint8_t ccs = (classic != 0U) ? 1U : 0U;
    if ((instance != DK_LIN_INSTANCE) || (baud < 1000U) || (baud > 20000U)) { return DK_E_PARAM; }
    if (g_lin_on[instance] != 0U) { return ((g_lin_baud == baud) && (g_lin_ccs == ccs)) ? DK_OK : DK_E_PARAM; }
    g_lin_baud = baud;
    g_lin_ccs = ccs;
    g_lin_on[instance] = 1U;
    return DK_OK;
}

dk_status_t dk_lin_frame(uint8_t instance, uint8_t frame_id, uint8_t publish, const uint8_t data[8], uint8_t resp[8])
{
    char key[KEY_LEN];
    char val[24];
    dk_status_t f;
    const char *v;
    if ((instance >= DK_UART_INSTANCES) || (frame_id > 63U) || (data == NULL) || (resp == NULL)) { return DK_E_PARAM; }
    if (g_lin_on[instance] == 0U) { return DK_E_DEVICE; }
    (void)snprintf(key, sizeof(key), "lin.%u.%u", (unsigned)instance, (unsigned)frame_id);
    v = take(key, &f);
    if (f != DK_OK) { return f; }
    if (publish != 0U) {
        hex(data, 8U, val, sizeof(val));
        trace("w", key, val);
        return DK_OK;
    }
    if ((v == NULL) || (unhex(v, resp, 8U) != 8U)) { return DK_E_TIMEOUT; }
    hex(resp, 8U, val, sizeof(val));
    trace("r", key, val);
    return DK_OK;
}

/*
 * Purpose: Host model of a DSPI transfer.
 * Rationale: The bytes sent are traced as w:spi.<m>.<cs>; the bytes received come from stimulus
 *            spi.<m>.<cs> (hex), and missing bytes read 0xFF, as from an undriven MISO line (DP-011).
 * Reference: Req: HW-08, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
dk_status_t dk_spi_init(uint8_t module, uint8_t cs, uint32_t baud, uint8_t format)
{
    /* Same rules as the target: exact rate, DSPI_2/3 have CS0..CS3 only, one baud and format. */
    uint32_t pbr;
    uint32_t br;
    if ((module >= DK_SPI_MODULES) || ((format & 0xF0U) != 0U) || (dk_spi_divider(baud, &pbr, &br) == 0)) {
        return DK_E_PARAM;
    }
    if (cs >= k_spi_pins[module].ncs) { return DK_E_PARAM; }
    if ((g_spi_baud[module] != 0U) && ((g_spi_baud[module] != baud) || (g_spi_fmt[module] != format))) {
        return DK_E_BUSY;
    }
    g_spi_baud[module] = baud;
    g_spi_fmt[module] = format;
    return DK_OK;
}

dk_status_t dk_spi_xfer(uint8_t module, uint8_t cs, const uint8_t tx[8], uint8_t len, uint8_t rx[8])
{
    char key[KEY_LEN];
    char val[24];
    dk_status_t f;
    const char *v;
    uint16_t n = 0U;
    uint8_t i;
    if ((module >= DK_SPI_MODULES) || (cs >= DK_SPI_CS) || (tx == NULL) || (rx == NULL) || (len > 8U)) { return DK_E_PARAM; }
    if (g_spi_baud[module] == 0U) { return DK_E_DEVICE; }
    (void)snprintf(key, sizeof(key), "spi.%u.%u", (unsigned)module, (unsigned)cs);
    v = take(key, &f);
    if (f != DK_OK) { return f; }
    hex(tx, len, val, sizeof(val));
    trace("w", key, val);
    if (v != NULL) { n = unhex(v, rx, len); }
    for (i = (uint8_t)n; i < 8U; i++) { rx[i] = (i < len) ? 0xFFU : 0U; }
    return DK_OK;
}

/*
 * Purpose: Host model of a SENT fast-channel receiver on SRX module m, channel c.
 * Rationale: Stimulus sent.<m>.<c> is six hex digits, one per nibble, at the step a frame arrives
 *            (exact k, like a one-shot event); other steps hold the last frame with fresh = 0.
 *            Nibbles past the configured count read 0, as on the target. A CRC error is injected
 *            with fault.sent.<m>.<c> (DP-011). The configuration is checked by the target's rules
 *            (pad from k_sent_in, tick, nibbles, CRC) so a model that simulates also builds.
 * Reference: Req: HW-09, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-09-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
dk_status_t dk_sent_init(uint8_t module, uint8_t channel, const dk_sent_cfg_t *cfg)
{
    uint8_t k;
    uint8_t ok = 0U;
    if ((module >= DK_SENT_MODULES) || (channel >= DK_SENT_CHANNELS) || (cfg == NULL)) { return DK_E_PARAM; }
    if ((cfg->tick_us < 1U) || (cfg->tick_us > DK_SENT_TICK_MAX_US) || (cfg->nibbles < 1U) || (cfg->nibbles > 6U)
        || (cfg->crc > DK_SENT_CRC_OFF) || (cfg->pause > 1U) || (cfg->cal25 > 1U)) { return DK_E_PARAM; }
    for (k = 0U; k < DK_SENT_PADS; k++) {
        if ((cfg->pad != DK_ROUTE_NONE) && (k_sent_in[module][channel][k].pad == cfg->pad)) { ok = 1U; }
    }
    if (ok == 0U) { return DK_E_PARAM; }
    g_sent_on[module][channel] = 1U;
    g_sent_count[module][channel] = cfg->nibbles;
    memset(g_sent_nib[module][channel], 0, 6U);
    return DK_OK;
}

dk_status_t dk_sent_read(uint8_t module, uint8_t channel, uint8_t nibbles[6], uint8_t *fresh)
{
    char key[KEY_LEN];
    char val[8];
    dk_status_t f;
    const char *v;
    ctr_t *c;
    uint8_t i;
    if ((module >= DK_SENT_MODULES) || (channel >= DK_SENT_CHANNELS) || (nibbles == NULL) || (fresh == NULL)) { return DK_E_PARAM; }
    if (g_sent_on[module][channel] == 0U) { return DK_E_DEVICE; }
    (void)snprintf(key, sizeof(key), "sent.%u.%u", (unsigned)module, (unsigned)channel);
    load();
    c = counter(key);
    v = (c == NULL) ? NULL : lookup_exact(key, c->count);
    (void)take(key, &f);
    *fresh = 0U;
    if (f == DK_OK && v != NULL && strlen(v) >= 6U) {
        for (i = 0U; i < 6U; i++) {
            char h[2] = { v[i], '\0' };
            g_sent_nib[module][channel][i] = (i < g_sent_count[module][channel]) ? (uint8_t)(strtoul(h, NULL, 16) & 0xFUL) : 0U;
            val[i] = v[i];
        }
        val[6] = '\0';
        *fresh = 1U;
        trace("r", key, val);
    }
    memcpy(nibbles, g_sent_nib[module][channel], 6U);
    return f;
}

/*
 * Purpose: Host model of an eDMA 8-byte copy.
 * Rationale: The copy completes within the step, as the polled target driver does; started copies
 *            are traced as w:edma.<ch> and fault.edma.<ch> injects a transfer error (DP-011).
 * Reference: Req: HW-11, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
dk_status_t dk_edma_init(uint8_t channel)
{
    if (channel >= DK_EDMA_CHANNELS) { return DK_E_PARAM; }
    g_edma_on[channel] = 1U;
    return DK_OK;
}

dk_status_t dk_edma_copy8(uint8_t channel, uint8_t start, const uint8_t src[8], uint8_t dst[8], uint8_t *done)
{
    char key[KEY_LEN];
    char val[24];
    dk_status_t f;
    if ((channel >= DK_EDMA_CHANNELS) || (src == NULL) || (dst == NULL) || (done == NULL)) { return DK_E_PARAM; }
    if (g_edma_on[channel] == 0U) { return DK_E_DEVICE; }
    *done = 0U;
    if (start == 0U) { return DK_OK; }
    (void)snprintf(key, sizeof(key), "edma.%u", (unsigned)channel);
    (void)take(key, &f);
    if (f != DK_OK) { return f; }
    memcpy(dst, src, 8U);
    *done = 1U;
    hex(dst, 8U, val, sizeof(val));
    trace("w", key, val);
    return DK_OK;
}

/*
 * Purpose: Host model of the INTC software interrupts (HW-11-2).
 * Rationale: On the host nothing preempts, so raise runs the channel's ISR at once: it counts and
 *            calls the registered handler, which is what the target ISR does as soon as the INTC
 *            takes the request.
 * Reference: Req: HW-11-2, plans/20261223_025308_vendor-example-coder-remakes.md
 */
static dk_swi_fn_t g_swi_fn[DK_SWI_LAST + 1U];
static uint32_t g_swi_count[DK_SWI_LAST + 1U];

static int swi_bad(uint8_t ch)
{
    return (ch < DK_SWI_FIRST) || (ch > DK_SWI_LAST);
}

dk_status_t dk_swi_init(uint8_t ch, uint8_t prio, dk_swi_fn_t fn)
{
    if (swi_bad(ch) || (prio < 1U) || (prio > 15U)) { return DK_E_PARAM; }
    g_swi_fn[ch] = fn;
    g_swi_count[ch] = 0U;
    return DK_OK;
}

dk_status_t dk_swi_raise(uint8_t ch)
{
    if (swi_bad(ch)) { return DK_E_PARAM; }
    dk_swi_isr(ch);
    return DK_OK;
}

dk_status_t dk_swi_take(uint8_t ch, uint32_t *count)
{
    if (swi_bad(ch) || (count == NULL)) { return DK_E_PARAM; }
    *count = g_swi_count[ch];
    g_swi_count[ch] = 0U;
    return DK_OK;
}

void dk_swi_isr(uint8_t ch)
{
    g_swi_count[ch]++;
    if (g_swi_fn[ch] != NULL) { g_swi_fn[ch](); }
}

/*
 * Purpose: Host model of the runtime task profile: no scheduler runs on the host, so every field
 *          is 0, a deterministic value (SSS003).
 * Reference: Req: IRS011, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
 */
dk_status_t dk_rt_profile_read(uint8_t task, uint32_t out[6])
{
    uint8_t i;
    if ((task >= DK_RT_PROFILE_TASKS) || (out == NULL)) { return DK_E_PARAM; }
    for (i = 0U; i < DK_RT_PROFILE_FIELDS; i++) { out[i] = 0UL; }
    return DK_OK;
}

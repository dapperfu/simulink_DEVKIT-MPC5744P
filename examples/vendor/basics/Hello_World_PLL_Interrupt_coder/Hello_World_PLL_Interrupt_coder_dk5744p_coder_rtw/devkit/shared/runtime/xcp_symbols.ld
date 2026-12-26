/*
 * Purpose: Keep the XCP symbol records (XCP_MEAS, XCP_CAL, dk_rt_prof) through
 *   --gc-sections and define their bounds for xcp_symbols.c.
 * Rationale: xcp_symbols.c refers to __start/__stop_xcp_symbols weakly, and
 *   lld does not keep a section for a weak reference, so every record was
 *   dropped. Added after the vendored scripts instead of editing them.
 * Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
 */
SECTIONS
{
    xcp_symbols : ALIGN(4)
    {
        PROVIDE(__start_xcp_symbols = .);
        KEEP(*(xcp_symbols))
        PROVIDE(__stop_xcp_symbols = .);
    } > dk_rodata
}
INSERT AFTER .rodata;

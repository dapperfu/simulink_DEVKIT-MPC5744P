/*
 * Purpose: Assemble the Trampoline port file tpl_board_vectors.s through the C preprocessor.
 * Rationale: The upstream port files end in .s, which compilers assemble without
 *   preprocessing, but they use #include and macros. One wrapper per file, since
 *   the files reuse local label names.
 * Reference: Req: DP-012-9, plans/20261224_162159_trampoline-os-runtime.md
 */
#include "tpl_board_vectors.s"

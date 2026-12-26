/*
 * Purpose: Give INFINITY and NAN compile-time constant values before EWL's
 *   cmath defines them.
 * Rationale: EWL defines both by reading a float from memory, which is not a
 *   constant, and the generated rt_nonfinite.c uses them in static
 *   initializers. cmath guards both with #ifndef, so defining them first wins.
 * Constraints: Force-included through DK_CFLAGS (runtime.mk); clang only.
 * Reference: Req: DP-012
 */
#ifndef DK_EWL_FP_H
#define DK_EWL_FP_H

#define INFINITY (__builtin_inff())
#define NAN      (__builtin_nanf(""))

#endif /* DK_EWL_FP_H */

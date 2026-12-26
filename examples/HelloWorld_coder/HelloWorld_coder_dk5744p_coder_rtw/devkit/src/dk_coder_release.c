/*
 * Purpose: Path B terminate hook so every simulation starts from the host model's reset state.
 * Rationale: The shared host model keeps per-resource read counts; Path A resets it at
 *   terminate with dk_host_reset(), and Path B must match (DP-004). Target builds have no host
 *   model, so the call compiles away there.
 * Reference: Req: DP-004, DP-011, SIL-002-1, plans/20261222_125823_path-b-system-object-target.md
 */
#include "dk_coder_release.h"
#ifdef DK_DRIVER_IMPL_HOST
#include "dk_hal_host.h"
#endif

void dk_coder_release(void)
{
#ifdef DK_DRIVER_IMPL_HOST
    dk_host_reset();
#endif
}

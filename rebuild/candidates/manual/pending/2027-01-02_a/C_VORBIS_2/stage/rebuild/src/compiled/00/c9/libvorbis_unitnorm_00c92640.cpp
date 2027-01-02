// libvorbis::unitnorm(float x) -- return +1.0f or -1.0f with the sign of x (bit surgery on the float)
// Leaf: @unitnorm@4
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C92640, 25 bytes. libvorbis 1.0.1 lib/scales.h (a static helper each
//   including TU gets; this copy is psy.c's, used by _vp_couple), compiled as C with /Gr: `__fastcall` with the
//   float on the stack (`ret 4`). No callees.
// Option S thin row (owner ruling 2026-11-24) of 0x00C94810: both functions belong to libvorbis 1.0.1, lib/psy.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /Gr).
#include "../src/compiled/00/c9/global_vpnoisenormalize_00c94810.cpp"

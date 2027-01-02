// libvorbis::dipole_hypot(float a, float b) -- signed "dipole" magnitude of a coupled M/A pair: sqrt(a^2 +- b^2) with the sign picked by the quadrant
// Leaf: @dipole_hypot@8
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C94310, 213 bytes. libvorbis 1.0.1 lib/psy.c (static, used by
//   _vp_quantize_couple_memo for the lines below the point-stereo limit), compiled as C with /Gr: `__fastcall`
//   with both floats on the stack (`ret 8`). No callees; sqrt is the x87 intrinsic (`fsqrt`).
// Option S thin row (owner ruling 2026-11-24) of 0x00C94490: both functions belong to libvorbis 1.0.1, lib/psy.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /Gr).
#include "../src/compiled/00/c9/global_vpquantizecouplememo_00c94490.cpp"

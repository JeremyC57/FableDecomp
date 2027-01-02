// libvorbis::mdct_butterfly_generic(float* T, float* x, int points, int trigint) -- mdct.c: N/stage-point generic MDCT butterfly (in place, two registers): walks x from the top half down in blocks of 8 floats, adding the upper half into the lower and rotating the differences by the trig table T, stepping T by trigint per pair
// Vendor-proof: libvorbis-1.0.1(lib/mdct.c) @mdct_butterfly_generic@16 -- 269 bytes verified against Fable.exe 0x00C9C2F0
// Leaf: _mdct_butterfly_generic@16
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C9C2F0, length 269 bytes; sole caller mdct_butterflies 0x00C9C400
// (the inner `for (j...)` loop, after the mdct_butterfly_first 0x00C9C1E0 call).
// Library: libvorbis 1.0.1 lib/mdct.c inside libpk's statically linked Xiph decoder ("Xiph.Org libVorbis I 20030909");
// no PDB/RTTI, so the name is the libvorbis one. Identity: the block offsets x1[6..7], x1[4..5], x1[2..3], x1[0..1]
// against x2[..], each pair rotated by T[0]/T[1] and followed by `T += trigint` (the stack argument, scaled by 4 into
// esi once), then x1 -= 8, x2 -= 8, while (x2 >= x): mdct_butterfly_generic verbatim, the 4-argument sibling of the
// landed mdct_butterfly_first.
// Option S thin row (owner ruling 2026-11-24) of 0x00C9C620: both functions belong to libvorbis 1.0.1, lib/mdct.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/c9/libvorbis_mdctbackward_00c9c620.cpp"

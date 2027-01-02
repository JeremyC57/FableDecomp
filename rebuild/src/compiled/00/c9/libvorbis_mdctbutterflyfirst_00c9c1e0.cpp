// libvorbis::mdct_butterfly_first(float* T, float* x, int points) -- mdct.c: first-stage N-point MDCT butterfly (in place, two registers): walks x from the top half down in blocks of 8 floats, adding the upper half into the lower and rotating the differences by the trig table T (16 floats per block)
// Vendor-proof: libvorbis-1.0.1(lib/mdct.c) @mdct_butterfly_first@12 -- 259 bytes verified against Fable.exe 0x00C9C1E0
// Leaf: _mdct_butterfly_first
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C9C1E0, length 259 bytes; sole caller mdct_butterflies 0x00C9C400
// (call at 0x00C9C421).
// Library: libvorbis 1.0.1 lib/mdct.c inside libpk's statically linked Xiph decoder (0xC908E0..0xC9FDF0, "Xiph.Org
// libVorbis I 20030909"); no PDB/RTTI, so the name is the libvorbis one. Identity: the block offsets (x1[6..7], x1[4..5],
// x1[2..3], x1[0..1] against x2[..]; T[0,1], T[4,5], T[8,9], T[12,13]; x1-=8, x2-=8, T+=16, while(x2>=x)) are
// mdct_butterfly_first verbatim, and its caller 0x00C9C400 is mdct_butterflies (`stages = log2n-5; if(--stages>0)`
// then this call, then the mdct_butterfly_generic 0x00C9C2F0 double loop and the mdct_butterfly_32 0x00C9C000 loop).
// C linkage (the extern "C" block) gives the C symbol `_mdct_butterfly_first`.
// Option S thin row (owner ruling 2026-11-24) of 0x00C9C620: both functions belong to libvorbis 1.0.1, lib/mdct.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/c9/libvorbis_mdctbackward_00c9c620.cpp"

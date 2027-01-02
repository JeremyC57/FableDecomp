// libvorbis::todB(const float* x) -- scales.h: 20*log10(|x|) approximated from the IEEE bit pattern ((x's bits & 0x7fffffff) * 7.17711438e-7f - 764.27118f)
// Vendor-proof: libvorbis-1.0.1(lib/analysis.c) @todB@4 -- 29 bytes verified against Fable.exe 0x00C90D40
// Leaf: @todB@4
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C90D40, 29 bytes (one of three private copies: 0x00C90D40, 0x00C9DD40, 0x00C9EF70).
//   Constants 7.17711438e-7f @ 0x012BF264, 764.27118f @ 0x012BF260.
// Label correction: the parked CUnprovenLogScale_00c90d40::ApproximateLevel is descriptive; the body is libvorbis todB.
// Original libvorbis scales.h; BSD-style terms in reference COPYING.
// Option S thin row (owner ruling 2026-11-24) of 0x00C90D60: both functions belong to libvorbis 1.0.1, lib/analysis.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /Gr /GS).
#include "../src/compiled/00/c9/libvorbis_analysisoutputalways_00c90d60.cpp"

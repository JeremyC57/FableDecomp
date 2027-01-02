// libvorbis::mdct_butterflies(mdct_lookup* init, DATA_TYPE* x, int points) -- run the MDCT butterfly stages (first, generic per stage, then the 32-point tail)
// Vendor-proof: libvorbis-1.0.1(lib/mdct.c) @mdct_butterflies@12 -- 185 bytes verified against Fable.exe 0x00C9C400
// Leaf: _mdct_butterflies@12
// Retail: Fable.exe @ 0x00C9C400, 185 bytes. libvorbis 1.0.1 lib/mdct.c (STIN, out of line under LTCG). Grades: 1.
// The bodies are the shipped libvorbis 1.0.1 mdct.c source (butterfly_32 / generic as in mdct.c; only mdct_butterflies is graded here).
// Option S thin row (owner ruling 2026-11-24) of 0x00C9C620: both functions belong to libvorbis 1.0.1, lib/mdct.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/c9/libvorbis_mdctbackward_00c9c620.cpp"

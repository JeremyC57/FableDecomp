// Leaf: @LACING_ADJUST@4
// Flags: /O2 /Oy /W3 /TC /Gr
// @LACING_ADJUST@4
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C9CB60.
// Vendor-proof: libvorbis-1.0.1(lib/bitrate.c) @LACING_ADJUST@4 -- 24 bytes verified against Fable.exe 0x00C9CB60
// Option S thin row (owner ruling 2026-11-24) of 0x00C9CC60: both functions belong to libvorbis 1.0.1, lib/bitrate.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /TC /Gr).
#include "../src/compiled/00/c9/libvorbis_limitsum_00c9cc60.cpp"

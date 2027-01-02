// libvorbis::floater_interpolate(bitrate_manager_state* bm, vorbis_info* vi, double desired_rate) -- pick the average-bitrate bin whose rate is closest to desired_rate, starting from rint(avgfloat)
// Vendor-proof: libvorbis-1.0.1(lib/bitrate.c) @floater_interpolate@16 -- 211 bytes verified against Fable.exe 0x00C9CB80
// Retail: Fable.exe @ 0x00C9CB80, 211 bytes. libvorbis 1.0.1 lib/bitrate.c (static). Callees: floor import [0x01440100], __ftol2 0x00BFEA70. Data: 0.5 @ 0x012316F0, 2^32 @ 0x012387C8 (the unsigned avg_sampleacc). Grades: 1.
// The body is the shipped libvorbis 1.0.1 source; the register convention is VC7.1's own private one for the same-TU static.
// Leaf: _floater_interpolate@16
// Flags: /O2 /Oy /W3 /TC /Gr
// Option S thin row (owner ruling 2026-11-24) of 0x00C9CC60: both functions belong to libvorbis 1.0.1, lib/bitrate.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /TC /Gr).
#include "../src/compiled/00/c9/libvorbis_limitsum_00c9cc60.cpp"

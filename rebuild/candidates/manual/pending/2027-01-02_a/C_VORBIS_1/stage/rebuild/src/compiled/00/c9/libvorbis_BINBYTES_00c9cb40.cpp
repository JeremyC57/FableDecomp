// libvorbis::BINBYTES(bitrate_manager_state* bm, long pos, long bin) -- bitrate.c: the byte count queued for packet slot `pos` in bitrate bin `bin` (queue_binned[pos * queue_bins + bin])
// Vendor-proof: libvorbis-1.0.1(lib/bitrate.c) @BINBYTES@12 -- 18 bytes verified against Fable.exe 0x00C9CB40
// Leaf: @BINBYTES@12
// Flags: /O2 /Oy /W3 /TC /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C9CB40, 18 bytes. Layout: libvorbis 1.0.1 bitrate.h bitrate_manager_state
//   {queue_binned +0x00, queue_actual +0x04, queue_size +0x08, queue_head +0x0C, queue_bins +0x10, ...}.
// Label correction: the catalog's CTopologySizeGrid::Hora is propagated; the parked struct is bitrate_manager_state.
// Original libvorbis bitrate.c; BSD-style terms in reference COPYING.
// Option S thin row (owner ruling 2026-11-24) of 0x00C9CC60: both functions belong to libvorbis 1.0.1, lib/bitrate.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /TC /Gr).
#include "../src/compiled/00/c9/libvorbis_limitsum_00c9cc60.cpp"

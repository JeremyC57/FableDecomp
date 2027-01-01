// flush_pending(z_streamp strm) -- zlib 1.2.1 deflate.c flush_pending: copy as much pending output as fits into next_out and advance both cursors and the totals
// Vendor-proof: zlib-1.2.1(deflate.c) _flush_pending -- 100 bytes verified against Fable.exe 0x00C00630
// Leaf: _flush_pending
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C00630, 100 bytes, static in deflate.c, so VC7.1 chooses the registers of its arguments.
// Option S thin row: the unit is deflate.c of zlib 1.2.1 in the row of z_deflate 0x00C006A0.
#include "../src/compiled/00/c0/global_00c006a0_00c006a0.cpp"

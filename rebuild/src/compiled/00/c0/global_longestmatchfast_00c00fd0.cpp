// longest_match_fast(deflate_state* s, IPos cur_match) -- zlib 1.2.1 deflate.c longest_match_fast: Z_RLE / FASTEST single-candidate match length at cur_match (8-way unrolled compare up to MAX_MATCH)
// Vendor-proof: zlib-1.2.1(deflate.c) _longest_match_fast -- 192 bytes verified against Fable.exe 0x00C00FD0
// Leaf: _longest_match_fast
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C00FD0, 192 bytes, static in deflate.c, so VC7.1 chooses the registers of its arguments.
// Option S thin row: the unit is deflate.c of zlib 1.2.1 in the row of z_deflate 0x00C006A0.
#include "../src/compiled/00/c0/global_00c006a0_00c006a0.cpp"

// longest_match(deflate_state* s, IPos cur_match) -- zlib 1.2.1 deflate.c longest_match: walk the hash chain from cur_match and return the length of the longest match (match_start set to its position)
// Vendor-proof: zlib-1.2.1(deflate.c) _longest_match -- 359 bytes verified against Fable.exe 0x00C00E60
// Leaf: _longest_match
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C00E60, 359 bytes, static in deflate.c, so VC7.1 chooses the registers of its arguments.
// Option S thin row: the unit is deflate.c of zlib 1.2.1 in the row of z_deflate 0x00C006A0.
#include "../src/compiled/00/c0/global_00c006a0_00c006a0.cpp"

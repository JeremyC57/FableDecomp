// deflate_fast(deflate_state* s, int flush) -- zlib 1.2.1 deflate.c deflate_fast: compress without lazy matching (levels 1-3): insert each string into the hash chains, take the longest match (or the RLE match for Z_RLE) at once, tally matches and literals and flush a block whenever the literal buffer fills
// Vendor-proof: zlib-1.2.1(deflate.c) _deflate_fast -- 909 bytes verified against Fable.exe 0x00C013C0
// Leaf: _deflate_fast
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C013C0, 909 bytes, static in deflate.c; __cdecl, because configuration_table holds its address.
// Option S thin row: the unit is deflate.c of zlib 1.2.1 in the row of z_deflate 0x00C006A0.
#include "../src/compiled/00/c0/global_00c006a0_00c006a0.cpp"

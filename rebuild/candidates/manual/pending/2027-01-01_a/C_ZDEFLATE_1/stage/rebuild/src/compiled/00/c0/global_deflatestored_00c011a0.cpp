// deflate_stored(deflate_state* s, int flush) -- zlib 1.2.1 deflate.c deflate_stored: copy input to stored (uncompressed) blocks of at most min(0xffff, pending_buf_size-5) bytes, flushing whenever the block fills or the window would overflow
// Vendor-proof: zlib-1.2.1(deflate.c) _deflate_stored -- 529 bytes verified against Fable.exe 0x00C011A0
// Leaf: _deflate_stored
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C011A0, 529 bytes, static in deflate.c; __cdecl, because configuration_table holds its address.
// Option S thin row: the unit is deflate.c of zlib 1.2.1 in the row of z_deflate 0x00C006A0.
#include "../src/compiled/00/c0/global_00c006a0_00c006a0.cpp"

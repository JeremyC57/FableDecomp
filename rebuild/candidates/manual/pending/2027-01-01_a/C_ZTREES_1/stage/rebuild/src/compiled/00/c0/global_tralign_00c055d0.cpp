// _tr_align(deflate_state* s) -- zlib 1.2.1 trees.c _tr_align: send one empty static block (3 header bits + the 7-bit END_BLOCK code) to give inflate enough lookahead, flush the bit buffer, and send a second empty block when fewer than 9 bits of lookahead were sent
// Vendor-proof: zlib-1.2.1(trees.c) __tr_align -- 497 bytes verified against Fable.exe 0x00C055D0
// Leaf: __tr_align
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C055D0, 497 bytes, __cdecl.
// Option S thin row: the unit is trees.c of zlib 1.2.1 in the row of _tr_flush_block 0x00C057D0.
#include "../src/compiled/00/c0/global_trflushblock_00c057d0.cpp"

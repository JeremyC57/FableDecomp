// gen_bitlen(deflate_state* s, tree_desc* desc) -- zlib 1.2.1 trees.c gen_bitlen: compute optimal bit lengths for a tree and update opt_len/static_len, fixing overflow
// Vendor-proof: zlib-1.2.1(trees.c) _gen_bitlen -- 563 bytes verified against Fable.exe 0x00C04020
// Leaf: _gen_bitlen
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C04020, 563 bytes, static in trees.c, so VC7.1 chooses the registers of its arguments.
// Option S thin row: the unit is trees.c of zlib 1.2.1 in the row of _tr_flush_block 0x00C057D0.
#include "../src/compiled/00/c0/global_trflushblock_00c057d0.cpp"

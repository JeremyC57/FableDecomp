// init_block(deflate_state* s) -- zlib 1.2.1 trees.c init_block (static): zero the literal/length, distance and bit-length tree frequencies, seed END_BLOCK with 1 and clear the block statistics
// Vendor-proof: zlib-1.2.1(trees.c) _init_block -- 100 bytes verified against Fable.exe 0x00C03EE0
// Leaf: _init_block
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C03EE0, 100 bytes, static in trees.c, so VC7.1 chooses the registers of its arguments.
// Option S thin row: the unit is trees.c of zlib 1.2.1 in the row of _tr_flush_block 0x00C057D0.
#include "../src/compiled/00/c0/global_trflushblock_00c057d0.cpp"

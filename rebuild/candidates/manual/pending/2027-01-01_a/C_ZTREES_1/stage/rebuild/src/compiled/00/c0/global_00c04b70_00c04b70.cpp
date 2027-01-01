// compress_block(deflate_state*, const ct_data*, const ct_data*) -- writes literal and match codes for a compressed block.
// Vendor-proof: zlib-1.2.1(trees.c) _compress_block -- 1055 bytes verified against Fable.exe 0x00C04B70
// Leaf: _compress_block
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C04B70, 1055 bytes, static in trees.c, so VC7.1 chooses the registers of its arguments.
// Option S thin row: the unit is trees.c of zlib 1.2.1 in the row of _tr_flush_block 0x00C057D0.
#include "../src/compiled/00/c0/global_trflushblock_00c057d0.cpp"

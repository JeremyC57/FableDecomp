// send_all_trees(deflate_state* s, int lcodes, int dcodes, int blcodes) -- zlib 1.2.1 trees.c send_all_trees: emit the literal/distance/bit-length code counts, the bit-length code lengths in bl_order, then the literal and distance trees
// Vendor-proof: zlib-1.2.1(trees.c) _send_all_trees -- 621 bytes verified against Fable.exe 0x00C04850
// Leaf: _send_all_trees
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C04850, 621 bytes, static in trees.c, so VC7.1 chooses the registers of its arguments.
// Option S thin row: the unit is trees.c of zlib 1.2.1 in the row of _tr_flush_block 0x00C057D0.
#include "../src/compiled/00/c0/global_trflushblock_00c057d0.cpp"

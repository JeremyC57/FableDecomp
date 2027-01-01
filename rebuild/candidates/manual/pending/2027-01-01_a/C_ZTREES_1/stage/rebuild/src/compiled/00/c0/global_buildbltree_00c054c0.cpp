// build_bl_tree(deflate_state* s) -- zlib 1.2.1 trees.c build_bl_tree: scan the literal and distance trees, build the bit-length tree and return the index of the last bl code to send
// Vendor-proof: zlib-1.2.1(trees.c) _build_bl_tree -- 108 bytes verified against Fable.exe 0x00C054C0
// Leaf: _build_bl_tree
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C054C0, 108 bytes, static in trees.c, so VC7.1 chooses the registers of its arguments.
// Option S thin row: the unit is trees.c of zlib 1.2.1 in the row of _tr_flush_block 0x00C057D0.
#include "../src/compiled/00/c0/global_trflushblock_00c057d0.cpp"

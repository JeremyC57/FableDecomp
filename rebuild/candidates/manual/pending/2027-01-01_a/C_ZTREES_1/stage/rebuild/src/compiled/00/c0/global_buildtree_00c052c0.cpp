// build_tree(deflate_state* s, tree_desc* desc) -- zlib 1.2.1 trees.c build_tree: build the Huffman tree for one tree_desc (heap of leaves, pair the two least frequent nodes until one remains), then gen_bitlen + gen_codes
// Vendor-proof: zlib-1.2.1(trees.c) _build_tree -- 498 bytes verified against Fable.exe 0x00C052C0
// Leaf: _build_tree
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C052C0, 498 bytes, static in trees.c, so VC7.1 chooses the registers of its arguments.
// Option S thin row: the unit is trees.c of zlib 1.2.1 in the row of _tr_flush_block 0x00C057D0.
#include "../src/compiled/00/c0/global_trflushblock_00c057d0.cpp"

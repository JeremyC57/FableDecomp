// pqdownheap(deflate_state* s, ct_data* tree, int k) -- zlib 1.2.1 trees.c pqdownheap: sift heap[k] down the frequency heap until both sons are larger (ties broken by depth)
// Vendor-proof: zlib-1.2.1(trees.c) _pqdownheap -- 196 bytes verified against Fable.exe 0x00C03F50
// Leaf: _pqdownheap
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C03F50, 196 bytes, static in trees.c, so VC7.1 chooses the registers of its arguments.
// Option S thin row: the unit is trees.c of zlib 1.2.1 in the row of _tr_flush_block 0x00C057D0.
#include "../src/compiled/00/c0/global_trflushblock_00c057d0.cpp"

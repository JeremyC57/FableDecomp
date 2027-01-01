// copy_block(deflate_state* s, charf* buf, unsigned len, int header) -- zlib 1.2.1 trees.c copy_block: byte-align and copy a stored block, with its LEN/NLEN header when asked
// Vendor-proof: zlib-1.2.1(trees.c) _copy_block -- 130 bytes verified against Fable.exe 0x00C05130
// Leaf: _copy_block
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C05130, 130 bytes, static in trees.c, so VC7.1 chooses the registers of its arguments.
// Option S thin row: the unit is trees.c of zlib 1.2.1 in the row of _tr_flush_block 0x00C057D0.
#include "../src/compiled/00/c0/global_trflushblock_00c057d0.cpp"

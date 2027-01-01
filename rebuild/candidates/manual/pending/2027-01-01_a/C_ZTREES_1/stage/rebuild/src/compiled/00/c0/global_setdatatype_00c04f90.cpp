// set_data_type(deflate_state* s) -- zlib 1.2.1 trees.c set_data_type: classify the block as Z_BINARY or Z_ASCII from the literal frequencies (control bytes 0..6 and 128..255 against a quarter of 7..127)
// Vendor-proof: zlib-1.2.1(trees.c) _set_data_type -- 129 bytes verified against Fable.exe 0x00C04F90
// Leaf: _set_data_type
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C04F90, 129 bytes, static in trees.c, so VC7.1 chooses the registers of its arguments.
// Option S thin row: the unit is trees.c of zlib 1.2.1 in the row of _tr_flush_block 0x00C057D0.
#include "../src/compiled/00/c0/global_trflushblock_00c057d0.cpp"

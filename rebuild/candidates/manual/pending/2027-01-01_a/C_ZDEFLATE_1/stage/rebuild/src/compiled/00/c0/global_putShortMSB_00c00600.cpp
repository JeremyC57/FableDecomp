// putShortMSB(deflate_state* s, uInt b) -- zlib 1.2.1 deflate.c putShortMSB: append b to the pending buffer as a big-endian 16-bit value (zlib header and adler trailer)
// Vendor-proof: zlib-1.2.1(deflate.c) _putShortMSB -- 39 bytes verified against Fable.exe 0x00C00600
// Leaf: _putShortMSB
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C00600, 39 bytes, static in deflate.c, so VC7.1 chooses the registers of its arguments.
// Option S thin row: the unit is deflate.c of zlib 1.2.1 in the row of z_deflate 0x00C006A0.
#include "../src/compiled/00/c0/global_00c006a0_00c006a0.cpp"

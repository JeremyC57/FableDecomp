// read_buf(z_streamp strm, Bytef* buf, unsigned size) -- zlib 1.2.1 deflate.c read_buf: move up to size input bytes into buf, updating adler32 (zlib wrap) or crc32 (gzip wrap)
// Vendor-proof: zlib-1.2.1(deflate.c) _read_buf -- 119 bytes verified against Fable.exe 0x00C00D50
// Leaf: _read_buf
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C00D50, 119 bytes, static in deflate.c, so VC7.1 chooses the registers of its arguments.
// Option S thin row: the unit is deflate.c of zlib 1.2.1 in the row of z_deflate 0x00C006A0.
#include "../src/compiled/00/c0/global_00c006a0_00c006a0.cpp"

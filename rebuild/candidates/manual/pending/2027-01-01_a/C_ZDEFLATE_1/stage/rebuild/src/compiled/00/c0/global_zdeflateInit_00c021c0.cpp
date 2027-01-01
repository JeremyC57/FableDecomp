// z_deflateInit_(z_streamp strm, int level, const char* version, int stream_size) -- zlib 1.2.1 deflateInit_: forward to deflateInit2_ with Z_DEFLATED, MAX_WBITS, DEF_MEM_LEVEL and Z_DEFAULT_STRATEGY
// Vendor-proof: zlib-1.2.1(deflate.c) _z_deflateInit_ -- 37 bytes verified against Fable.exe 0x00C021C0
// Leaf: _z_deflateInit_
// Flags: /GS /TC
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C021C0, 37 bytes, __cdecl.
// Option S thin row: the unit is deflate.c of zlib 1.2.1 in the row of z_deflate 0x00C006A0.
#include "../src/compiled/00/c0/global_00c006a0_00c006a0.cpp"

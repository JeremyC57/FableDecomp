// libvorbis::ilog2(unsigned int v) -- libvorbis info.c static helper: the bit length of v - 1 (0 for 0 and 1)
// Vendor-proof: libvorbis-1.0.1(lib/info.c) @ilog2@4 -- 24 bytes verified against Fable.exe 0x00C8DB60
// Leaf: @ilog2@4
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00c8db60, 24 bytes, v in ecx, plain `ret` (the LTCG __fastcall shape of the library's
//   register-argument functions). libvorbis 1.0.1 lib/info.c `static int ilog2(unsigned int v)` (libpk's statically linked
//   Xiph libvorbis, "Xiph.Org libVorbis I 20030909").
// Identity (proven): its caller 0x00C8E6E0 is info.c's _vorbis_pack_info: after the 32-bit rate / bitrate writes it calls this twice (0x00C8E75B, 0x00C8E76E) and writes each result with 4 bits -- `oggpack_write(opb, ilog2(ci->blocksizes[0]), 4)` and blocksizes[1]. Each libvorbis file that needs it has its own static copy (no identical-code folding).
// Shape (family L136): the libvorbis body verbatim; `if (v) --v;` folds into `test ecx,ecx ; je ; dec ecx ; je`, the loop
//   head aligned with a 7-byte `lea esp,[esp]`.
// TU: a file static of info.c, compiled with its caller 0x00C8E6E0, whose source is included below with no code of its own (Option S). Internal linkage:
//   the other copies of ilog2 in retail belong to other files of the library.
#include "../src/compiled/00/c8/libvorbis_vorbispackinfo_00c8e6e0.cpp"

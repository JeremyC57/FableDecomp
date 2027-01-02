// libvorbis::_encodepart(oggpack_buffer* opb, float* vec, int n, codebook* book, long* acc) -- residue encoder: code n/dim vectors of vec with their best codebook entries and return the number of bits written
// Vendor-proof: libvorbis-1.0.1(lib/res0.c) @_encodepart@20 -- 81 bytes verified against Fable.exe 0x00CA0620
// Leaf: @_encodepart@20
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA0620, 81 bytes, opb in ecx, vec in edx, n/book/acc on the stack (`ret 0Ch`).
//   libvorbis lib/res0.c (Xiph.Org libVorbis I 20030909 @ 0x00EBF240, compiled as C with /Gr: `__fastcall`).
// Identity: the res0.c body `step = n/dim; for (i < step) { entry = local_book_besterror(book, vec+i*dim);
//   bits += vorbis_book_encode(book, entry, opb); } return bits;` (TRAIN_RES off, so acc is unused). It sits directly
//   before _01class 0x00CA0680 (landed binding `__01class@16`), as in res0.c; its callers are the two residue
//   encoders' function-pointer arguments (`abs .text` refs at 0x00CA1178 / 0x00CA146C, i.e. _01forward's encode
//   argument). Label correction: the manifest row "CEnvironment::LookupLocalThemeIndex" is propagated.
// Option S thin row (owner ruling 2026-11-24) of 0x00CA02B0: both functions belong to libvorbis 1.0.1, lib/res0.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/ca/libvorbis_localbookbesterror_00ca02b0.cpp"

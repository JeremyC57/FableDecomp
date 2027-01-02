// libvorbis::vorbis_book_codelen(codebook* book, int entry) -- sharedbook.c: the codeword length in bits of an entry of an encode-side codebook (book->c->lengthlist[entry]); -1 when the book has no static_codebook behind it
// Leaf: @vorbis_book_codelen@8
// Flags: /TC /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C95C80, 18 bytes, LTCG `extern "C" __fastcall` (book in ecx, entry in edx, plain `ret`). No callees.
// Identity (two sources): (1) the body is libvorbis 1.0.1 lib/sharedbook.c vorbis_book_codelen verbatim (`book->c` test at +0x0C, then
//   c->lengthlist (+0x08) indexed by entry, else -1); (2) sharedbook.c file order: it follows vorbis_book_codeword 0x00C95C60 at the end of
//   the catalogued 642-byte extent of _best 0x00C95A10 (trim_oracle.tsv splits it; see the _best row). Uncatalogued start.
// Option S thin row (owner ruling 2026-11-24) of 0x00C95A10: both functions belong to libvorbis 1.0.1, lib/sharedbook.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /TC /Gr).
#include "../src/compiled/00/c9/libvorbis_best_00c95a10.cpp"

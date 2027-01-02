// libvorbis::vorbis_book_codeword(codebook* book, int entry) -- sharedbook.c: the bitstream codeword of an entry of an encode-side codebook (book->codelist[entry]); -1 when the book has no static_codebook behind it (decode books reorder their lists)
// Leaf: @vorbis_book_codeword@8
// Flags: /TC /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C95C60, 18 bytes, LTCG `extern "C" __fastcall` (book in ecx, entry in edx, plain `ret`). No callees.
// Identity (two sources): (1) the body is libvorbis 1.0.1 lib/sharedbook.c vorbis_book_codeword verbatim (`book->c` test at +0x0C, then
//   codelist +0x14 indexed by entry, else -1); (2) sharedbook.c file order: it follows _best 0x00C95A10 and precedes vorbis_book_codelen
//   0x00C95C80 (both in this TU), inside the catalogued 642-byte extent of _best (trim_oracle.tsv splits it; see the _best row).
//   Uncatalogued start; the caller is codebook.c's vorbis_book_encode 0x00C96140 shape (landed).
// Option S thin row (owner ruling 2026-11-24) of 0x00C95A10: both functions belong to libvorbis 1.0.1, lib/sharedbook.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /TC /Gr).
#include "../src/compiled/00/c9/libvorbis_best_00c95a10.cpp"

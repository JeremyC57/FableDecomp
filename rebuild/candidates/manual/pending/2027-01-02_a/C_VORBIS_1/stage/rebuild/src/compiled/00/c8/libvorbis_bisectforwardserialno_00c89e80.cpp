// libvorbis::_bisect_forward_serialno(OggVorbis_File* vf, ogg_int64_t begin, ogg_int64_t searched, ogg_int64_t end, long currentno, long m) -- vorbisfile.c: bisect for the end of the link with serial number currentno, recursing link by link; the last level allocates offsets/serialnos (links = m + 1); every level records its begin offset and serial
// Leaf: @_bisect_forward_serialno@36
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C89E80; convention as VC7.1 assigns it: __fastcall (vf ecx, currentno edx, begin/searched/end/m on the stack), `ret 1Ch`.
// Library: libvorbis 1.0.1 ("Xiph.Org libVorbis I 20030909") lib/vorbisfile.c as statically linked into libpk, with libpk's
//   PKCBufferedReader (Seek 0x00C4AFD0, Tell 0x00C4AA20, GetSize 0x00C4AA30, ReadBlock 0x00C4B890) in place of ov_callbacks.
//   No PDB/RTTI: the names are the Xiph static/API names; identity is the byte-exact vorbisfile.c body in its call graph.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"

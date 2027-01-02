// libvorbis::_ov_open1(void* f, OggVorbis_File* vf, char* initial, long ibytes) -- vorbisfile.c (libpk reader): partial open: probe seekability, zero the file state, seed the sync buffer from `initial`, allocate the single-link info/comment, init the stream and fetch the first link's headers (PARTOPEN, or ov_clear on failure)
// Leaf: __ov_open1@16
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8C9A0; convention as VC7.1 assigns it: initial in eax, vf in ebx, f and ibytes on the stack, `ret 8`.
// Library: libvorbis 1.0.1 ("Xiph.Org libVorbis I 20030909") lib/vorbisfile.c as statically linked into libpk, with libpk's
//   PKCBufferedReader (Seek 0x00C4AFD0, Tell 0x00C4AA20, GetSize 0x00C4AA30, ReadBlock 0x00C4B890) in place of ov_callbacks.
//   No PDB/RTTI: the names are the Xiph static/API names; identity is the byte-exact vorbisfile.c body in its call graph.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"

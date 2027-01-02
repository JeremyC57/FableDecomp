// libvorbis::_fetch_headers(OggVorbis_File* vf, vorbis_info* vi, vorbis_comment* vc, long* serialno, ogg_page* og_ptr) -- vorbisfile.c: read the first page (unless one is handed in), reset the logical stream to its serial number, then pull the three Vorbis header packets into vi/vc (OV_EBADHEADER / OV_ENOTVORBIS / OV_EREAD on failure, the info and comment cleared)
// Leaf: __fetch_headers@20
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8A0A0; convention as VC7.1 assigns it: og_ptr in eax, serialno in ecx, vf / vi / vc on the stack, `ret 0Ch`.
// Library: libvorbis 1.0.1 ("Xiph.Org libVorbis I 20030909") lib/vorbisfile.c as statically linked into libpk, with libpk's
//   PKCBufferedReader (Seek 0x00C4AFD0, Tell 0x00C4AA20, GetSize 0x00C4AA30, ReadBlock 0x00C4B890) in place of ov_callbacks.
//   No PDB/RTTI: the names are the Xiph static/API names; identity is the byte-exact vorbisfile.c body in its call graph.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"

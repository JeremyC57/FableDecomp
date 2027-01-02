// libvorbis::ov_clear(OggVorbis_File* vf) -- libvorbis 1.0.1 vorbisfile teardown: clear the block, DSP and stream state, every link's info and comment, free the link tables, clear the sync state and zero the file; returns 0
// Leaf: @ov_clear@4
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8A7E0, length 207 bytes (+ int3 padding), __fastcall (vf in ecx).
// Source: libvorbis 1.0.1 (20030909) lib/vorbisfile.c ov_clear, minus the `callbacks.close_func` call (libpk's copy
//   has no ov_callbacks: the 0x2C0-byte memset is sizeof(OggVorbis_File) without them).
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"

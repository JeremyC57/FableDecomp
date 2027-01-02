// libvorbis::ov_pcm_total(OggVorbis_File* vf, int i) -- libvorbis 1.0.1 vorbisfile: PCM length of link `i`, or of the whole file (the sum over links, recursively) when i < 0; OV_EINVAL when not open, not seekable or past the last link
// Leaf: @ov_pcm_total@8
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8AA80, length 104 bytes (+ int3 padding), __fastcall (vf in ecx,
//   i in edx), returns ogg_int64_t in edx:eax; recursive. Caller: COggVorbisStream::GetLength 0x00C88620 (tail jump,
//   i = -1).
// Source: libvorbis 1.0.1 (20030909) lib/vorbisfile.c ov_pcm_total, verbatim (pcmlengths holds two per link).
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"

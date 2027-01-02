// libvorbis::ov_raw_total(OggVorbis_File* vf, int i) -- Xiph vorbisfile.c: the compressed byte length of link i, or of the whole file when i < 0 (OV_EINVAL before opened, when unseekable or past the last link)
// Leaf: @ov_raw_total@8
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8AA00, 114 bytes, __fastcall (vf ecx, i edx), plain ret, 64-bit result.
// Library: libpk statically links the Xiph Ogg Vorbis decoder ("Xiph.Org libVorbis I 20030909" @0x012BF240; libpk fork of
//   vorbisfile.c without ov_callbacks, compiled /Gr: the API is extern "C" __fastcall, as the landed ov_* rows spell it).
// Identity: the vorbisfile.c body verbatim (ready_state +0x58 < OPENED, seekable +4, links +0x34, offsets +0x38:
//   offsets[i+1]-offsets[i]); its only caller is itself (0x00C8AA34); it precedes ov_pcm_total 0x00C8AA80, whose landed
//   body has the same shape. The catalog label (gap-scan) is a placeholder.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"

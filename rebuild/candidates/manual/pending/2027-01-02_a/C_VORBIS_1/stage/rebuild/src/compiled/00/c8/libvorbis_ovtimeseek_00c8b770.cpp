// libvorbis::ov_time_seek(OggVorbis_File* vf, double seconds) -- vorbisfile: translate a time offset in seconds to a pcm position (walk the links back from the last until the time falls inside one) and seek there with ov_pcm_seek; OV_EINVAL when not opened or out of range, OV_ENOSEEK when unseekable
// Leaf: @ov_time_seek@12
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8B770, length 257 bytes.
// Library: libpk's statically linked Xiph vorbisfile (libVorbis I 20030909, string @ 0x012BF240); no PDB/RTTI, so the
// name is the libvorbis API name. Identity: the body is vorbisfile.c 1.0.x ov_time_seek verbatim (OV_ENOSEEK -138 /
// OV_EINVAL -131 returns, the pcmlengths[link*2+1] / ov_time_total walk) and its tail calls ov_pcm_seek 0x00C8B490
// (bound @ov_pcm_seek@12); its twin 0x00C8B880 calls ov_pcm_seek_page 0x00C8AE90 = ov_time_seek_page, the next function
// in vorbisfile.c, which matches the source order (ov_time_seek, then ov_time_seek_page).
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"

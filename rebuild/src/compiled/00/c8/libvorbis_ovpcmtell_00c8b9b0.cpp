// libvorbis::ov_pcm_tell(OggVorbis_File* vf) -- Xiph vorbisfile.c: OV_EINVAL before the file is opened, else the current PCM offset
// Leaf: @ov_pcm_tell@4
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8B9B0, LTCG `__fastcall` (the Xiph API takes ecx/edx under the libpk link).
// Identity (sweep1, 2026-10-25; FINDINGS chunk 446 "renames only" list): the Xiph Ogg Vorbis decoder libpk links statically
//   ("Xiph.Org libVorbis I 20030909", agent446 NOTES.md); ready_state (+0x58) < OPENED (2) returns -131 as a 64-bit value, else pcm_offset (+0x50) -- the vorbisfile.c body; it precedes ov_time_tell 0x00C8B9D0 (agent446).
//   Real source name (the Xiph API), not a descriptive one.
// Label correction: the landed row was CCategory_GetHighlightedItem, a propagated game-side name over an invented model.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"

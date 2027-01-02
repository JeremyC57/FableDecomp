// libvorbis::ov_bitrate_instant(OggVorbis_File* vf) -- libvorbis 1.0.1 vorbisfile: the bitrate of the data decoded since the last call (bits / samples * rate, rounded), then reset both trackers; OV_EINVAL before the file is open, OV_FALSE when nothing was decoded
// Leaf: @ov_bitrate_instant@4
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8A960, length 102 bytes (+ int3 padding), __fastcall (vf in ecx).
//   Constants: double 0.0 at 0x0122ED70, 0.5 at 0x012316F0; _ftol 0x00BFEA70.
// Source: libvorbis 1.0.1 (20030909) lib/vorbisfile.c ov_bitrate_instant, verbatim.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"

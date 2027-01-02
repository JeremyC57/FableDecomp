// libvorbis::ov_time_tell(OggVorbis_File* vf) -- vorbisfile: current playback time in seconds: walk the links back from the last until the pcm offset falls inside one, then add that link's start time and the in-link sample offset over its rate
// Leaf: @ov_time_tell@4
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8B9D0, length 212 bytes (224 with padding).
// Library: libpk's statically linked Xiph vorbisfile (libVorbis I 20030909); no PDB/RTTI, libvorbis API name.
// Constants: 0.0 @ 0x0122ED70, (double)OV_EINVAL = -131.0 @ 0x012BF218.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"

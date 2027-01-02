// libvorbis::ov_crosslap(OggVorbis_File* vf1, OggVorbis_File* vf2) -- vorbisfile.c public API: cross-lap the end of vf1's current block into the start of vf2's next one (prime both, save vf1's lapping data with _ov_getlap into alloca'd per-channel buffers, expose vf2's lapping buffer with vorbis_synthesis_lapout, dump both channels through _analysis_output_always, then _ov_splice)
// Leaf: @ov_crosslap@8
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8C3E0, 416 bytes, __fastcall (vf1 in ecx, vf2 in edx), plain `ret`; ebp frame for the
//   alloca'd lapping buffers (`call __alloca_probe` 0x00BFEA30 with eax = size, `lea esp,[ebp-2Ch]` epilogues).
// Identity (two sources): (1) the body is Xiph libvorbis vorbisfile.c `ov_crosslap` verbatim (the "libVorbis I 20030909"
//   post-1.0.1 CVS that libpk links, GOTCHAS chunk 446), including the two `_analysis_output_always("pcmL"/"pcmR", 0,
//   pcm[0|1], n1*2, 0, 0, 0)` debug dumps of that CVS snapshot (strings 0x012BF228 "pcmL" / 0x012BF220 "pcmR"); vf1 == vf2
//   returns 0, OV_EINVAL (-131) below OPENED (ready_state +0x58), _ov_initset(vf1), _ov_initprime(vf2), ov_info(vf,-1) and
//   ov_halfrate_p for both, n = vorbis_info_blocksize(vi,0) >> (1+hs), vorbis_window(&vf->vd (+0x1E0), 0); (2) its place in
//   retail follows upstream file order: _ov_getlap 0x00C8C240, ov_crosslap 0x00C8C3E0, _ov_64_seek_lap 0x00C8C580.
//   The manifest label "WorldMap_CompareAndBlend" is propagated and wrong.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"

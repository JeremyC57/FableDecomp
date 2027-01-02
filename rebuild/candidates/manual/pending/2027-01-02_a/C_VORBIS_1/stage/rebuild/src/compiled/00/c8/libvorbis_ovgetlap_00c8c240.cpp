// libvorbis::_ov_getlap(OggVorbis_File* vf, vorbis_info* vi, vorbis_dsp_state* vd, float** lappcm, int lapsize) -- vorbisfile.c: fill the per-channel lapping buffers with lapsize samples of decoded PCM (decoding packets as needed), then top up from vorbis_synthesis_lapout or zero the rest
// Leaf: __ov_getlap@20
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8C240, 406 bytes: a vorbisfile.c static, every argument on the stack, callee-pop
//   `ret 14h` (bound `__ov_getlap@20` by the landed caller _ov_64_seek_lap 0x00C8C580).
// Identity (two sources): (1) the body is Xiph libvorbis vorbisfile.c `_ov_getlap` verbatim, down to the upstream memset
//   length bug `sizeof(**pcm)*lapsize-lapcount` (retail `lea ebx,[edi*4] ; sub ebx,esi`); (2) its only caller is
//   _ov_64_seek_lap 0x00C8C580 (landed), which passes (vf, vi, &vf->vd, lappcm, n1) exactly as upstream.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"

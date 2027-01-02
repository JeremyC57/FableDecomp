// libvorbis::_ov_64_seek_lap(OggVorbis_File* vf, ogg_int64_t pos, int (*localseek)(OggVorbis_File*, ogg_int64_t)) -- Xiph vorbisfile.c static behind ov_raw_seek_lap / ov_pcm_seek_lap / ov_pcm_seek_page_lap: save the lapping data of the current link (_ov_getlap into alloca'd per-channel buffers), seek with the given seeker, prime the decoder, then cross-lap (_ov_splice) the saved data into the new position's first block
// Leaf: __ov_64_seek_lap@16
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8C580, 325 bytes: a vorbisfile.c static with a private convention -- vf in eax
//   (moved to esi), pos (8 bytes) and the seeker on the stack, callee-pop `ret 0Ch`; ebp frame for the alloca'd lapping
//   buffers (`call __alloca_probe` 0x00BFEA30 with eax = size, `lea esp,[ebp-28h]` epilogues).
// Identity (two sources): (1) the body is Xiph libvorbis vorbisfile.c `_ov_64_seek_lap` verbatim (the "libVorbis I 20030909"
//   post-1.0.1 CVS that libpk links, GOTCHAS chunk 446): OV_EINVAL (-131) below OPENED (ready_state +0x58), _ov_initset,
//   ov_info(vf,-1), ov_halfrate_p, n1 = vorbis_info_blocksize(vi,0) >> (1+hs), vorbis_window(&vf->vd (+0x1E0), 0),
//   per-channel alloca, _ov_getlap, localseek(vf,pos), _ov_initprime, the second link's ch2/n2/w2,
//   vorbis_synthesis_lapout and _ov_splice; (2) its three callers 0x00C8C6D0 / 0x00C8C6F0 / 0x00C8C710 are the vorbisfile
//   wrappers `return _ov_64_seek_lap(vf,pos,<seeker>)` passing ov_raw_seek 0x00C8AB70, ov_pcm_seek 0x00C8B490 (bound
//   `@ov_pcm_seek@12`) and ov_pcm_seek_page 0x00C8AE90 (bound `@ov_pcm_seek_page@12`): ov_raw_seek_lap / ov_pcm_seek_lap /
//   ov_pcm_seek_page_lap. The manifest label "WorldMap_ProcessWithCallback" is propagated and wrong.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"

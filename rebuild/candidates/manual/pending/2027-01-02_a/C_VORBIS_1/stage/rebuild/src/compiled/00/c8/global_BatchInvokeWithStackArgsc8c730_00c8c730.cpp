// libvorbis::_ov_d_seek_lap(OggVorbis_File* vf, double pos, int (*localseek)(OggVorbis_File*, double)) -- Xiph vorbisfile.c static
// behind ov_time_seek_lap / ov_time_seek_page_lap: the double-position twin of _ov_64_seek_lap 0x00C8C580 (save the current
// link's lapping data in alloca'd per-channel buffers, seek, prime, then cross-lap with _ov_splice).
// Leaf: __ov_d_seek_lap@16
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8C730, 326 bytes: vorbisfile.c static with a private convention -- vf in eax (moved to
//   esi), pos (8 bytes) and the seeker on the stack, callee-pop `ret 0Ch`; ebp frame for the alloca'd buffers.
// Identity (two sources): (1) the body is Xiph libvorbis vorbisfile.c `_ov_d_seek_lap` verbatim (libVorbis I 20030909 as linked
//   by libpk): OV_EINVAL (-131) below OPENED, _ov_initset, ov_info(vf,-1), ov_halfrate_p, n1, vorbis_window, per-channel alloca,
//   _ov_getlap, localseek(vf,pos) through the pointer (__fastcall, vf in ecx, the double pushed), _ov_initprime, ch2/n2/w2,
//   vorbis_synthesis_lapout, _ov_splice; (2) its two callers 0x00C8C880 / 0x00C8C8A0 are `return _ov_d_seek_lap(vf,pos,<seeker>)`
//   passing ov_time_seek 0x00C8B770 (bound `@ov_time_seek@12`) and ov_time_seek_page 0x00C8B880 (`@ov_time_seek_page@12`):
//   ov_time_seek_lap / ov_time_seek_page_lap. The catalog name "Batch_InvokeWithStackArgs_c8c730" (module _global) is an
//   invented label (LABELS / NAME_FIXES proposal: libvorbis::_ov_d_seek_lap).
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"

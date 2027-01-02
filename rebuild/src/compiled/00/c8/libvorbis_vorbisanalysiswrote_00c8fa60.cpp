// libvorbis::vorbis_analysis_wrote(vorbis_dsp_state* v, int vals) -- libvorbis block.c: account for vals newly written samples (OV_EINVAL past the buffer; reverse-extrapolate the stream start once enough is buffered), or at end of stream (vals <= 0) pad three long blocks and LPC-extrapolate each channel into them (zeroes when too little data)
// Vendor-proof: libvorbis-1.0.1(lib/block.c) @vorbis_analysis_wrote@8 -- 307 bytes verified against Fable.exe 0x00C8FA60
// Leaf: @vorbis_analysis_wrote@8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8FA60, 307 bytes, extern "C" __fastcall (v ecx, vals edx, plain `ret`), ebp frame
//   for the 32-float LPC alloca (`mov eax,80h ; call __alloca_probe` 0x00BFEA30).
// Identity (two sources): (1) the body is Xiph libvorbis 1.0.1 lib/block.c `vorbis_analysis_wrote` verbatim (order 32,
//   OV_EINVAL -131 = 0xFFFFFF7D, ci->blocksizes[1]*3, v->eofflag / pcm_current / pcm_storage / preextrapolate / centerW at
//   +0x20 / +0x14 / +0x10 / +0x1C / +0x30 of the landed vorbis_dsp_state model), inside libpk's libVorbis block ("Xiph.Org
//   libVorbis I 20030909"); (2) its callees are the landed libvorbis API vorbis_analysis_buffer 0x00C8F880,
//   vorbis_lpc_from_data 0x00C9E5D0 (its float result dropped: `fstp st(0)`) and vorbis_lpc_predict 0x00C9E8F0, plus
//   block.c's static _preextrapolate_helper 0x00C8F960 (v in esi, the twin LPC body). The manifest label
//   "Audio_ProcessConvolutionBuffer" is descriptive.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8F960: both functions belong to libvorbis 1.0.1, lib/block.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/c8/libvorbis_preextrapolatehelper_00c8f960.cpp"

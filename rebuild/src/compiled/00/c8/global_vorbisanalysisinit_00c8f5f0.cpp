// vorbis_analysis_init(vorbis_dsp_state* v, vorbis_info* vi) -- libvorbis block.c: shared DSP init for encoding, then the global psychoacoustic lookup, the envelope state and the bitrate manager
// Vendor-proof: libvorbis-1.0.1(lib/block.c) @vorbis_analysis_init@8 -- 83 bytes verified against Fable.exe 0x00C8F5F0
// Leaf: @vorbis_analysis_init@8
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8F5F0, length 83 bytes (96 with padding).
// Library: libpk's statically linked Xiph vorbisfile/libvorbis/libogg ("Xiph.Org libVorbis I 20030909", a post-1.0.1 CVS
// tree with crosslap and halfrate support). No PDB/RTTI: the name is the Xiph API / static-function name.
// Reference body: the libvorbis body; _vp_global_look 0x00C91820, _ve_envelope_init 0x00C9DB40, vorbis_bitrate_init 0x00C9CD20 (all __fastcall), MSVCR71 calloc (0xB4-byte envelope_lookup).
// Option S thin row (owner ruling 2026-11-24) of 0x00C8F200: both functions belong to libvorbis 1.0.1, lib/block.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/c8/libvorbis_vdssharedinit_00c8f200.cpp"

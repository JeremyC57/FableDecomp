// libvorbis::ov_halfrate_p(OggVorbis_File* vf) -- Xiph vorbisfile.c: OV_EINVAL (-131) without decoder info, else vorbis_synthesis_halfrate_p(vf->vi)
// Leaf: @ov_halfrate_p@4
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8A920, LTCG `__fastcall` (the Xiph API takes ecx/edx under the libpk link).
// Identity (sweep1, 2026-10-25; FINDINGS chunk 446 "renames only" list): the Xiph Ogg Vorbis decoder libpk links statically
//   ("Xiph.Org libVorbis I 20030909", agent446 NOTES.md); vf->vi (+0x48 of OggVorbis_File) null gives -131 (OV_EINVAL), else the tail call to vorbis_synthesis_halfrate_p 0x00C8F050 -- the vorbisfile.c body; the landed row reached +0x48 through the engine CWorldMap header (a wrong class) and named the callee CRegionRouterCalls::Route.
//   Real source name (the Xiph API), not a descriptive one.
// Label correction: the landed row was CWorldMap::GetNextRegionOnRouteTo (through engine/CWorldMap.h), a propagated game-side name over an invented model.
// Option S thin row (owner ruling 2026-11-24) of 0x00C8BB20: both functions belong to libvorbis 1.0.1, lib/vorbisfile.c. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (/O2 /Oy /W3 /GS).
#include "../src/compiled/00/c8/libvorbis_ovread_00c8bb20.cpp"

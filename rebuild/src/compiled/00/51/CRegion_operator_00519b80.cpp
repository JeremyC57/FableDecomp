// Grade: RELOCATION_MATCH (Fable landing 2026-10-19 after the Codex review hold: test exercises a hand-written stand-in, not the candidate)
// CRegion::operator=(const CRegion&) -- assign every region member; the counted region-def pointer is re-targeted
// Retail: Fable.exe (TLC, VC7.1) @ 0x00519B80, 195 bytes.
// Callees: vector<long>::operator= 0x00454886 (manifest "CActiveFile::operator=", propagated), CCharString::operator=
//   0x0099EFB0, map<CCharString,C2DVector>::operator= 0x00517370 (manifest "LTextTreeWalkThrough_CopyAssignment").
// Layout: PDB (Ego_r) CRegion member names/types; the retail STLport vector<long> is 12 bytes (PDB 16), so Maps +0x00,
//   VisMaps +0x0c, Name +0x18, DisplayName +0x1c, RegionDefName +0x20, PDef +0x24, MiniMapGraphic +0x28,
//   MiniMapScale +0x2c, MiniMapOffset +0x30, MiniMapRegionExitTextOffsets (12-byte STLport map) +0x38,
//   WorldMapOffset +0x44, NameGraphicOffset +0x4c, the three flags +0x54..+0x56.
//   engine/CRegion.h carries the Ego_r 16-byte vectors (every member after Maps is 4..8 bytes late), so this row
//   uses a local model. CDefPointer releases its pointee through virtual slot 1 when the count at +0x04 drops to 0.
// NF48 (round 7): Maps / VisMaps are STLport 4.6.2 std::vector<long> (Ego_r.pdb CRegion) from the shared stlport/fable_containers.h
// (was the local CRetailVector<long>); FABLE_RETAIL_STLP_VECTOR_ASSIGN declares vector<long>::operator= (0x00454886) out of line.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00519b80 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??4CRegion@@QAEAAV0@ABV0@@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_LOADBINARY
#define FABLE_RETAIL_CREGION_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#include "engine/CRegion.h"

CRegion& CRegion::operator=(const CRegion& region)
{
    Maps = region.Maps;
    VisMaps = region.VisMaps;
    Name = region.Name;
    DisplayName = region.DisplayName;
    RegionDefName = region.RegionDefName;
    PDef = region.PDef;
    MiniMapGraphic = region.MiniMapGraphic;
    MiniMapScale = region.MiniMapScale;
    MiniMapOffset = region.MiniMapOffset;
    MiniMapRegionExitTextOffsets = region.MiniMapRegionExitTextOffsets;
    WorldMapOffset = region.WorldMapOffset;
    NameGraphicOffset = region.NameGraphicOffset;
    AppearOnWorldMap = region.AppearOnWorldMap;
    CreatureGenerationEnabled = region.CreatureGenerationEnabled;
    SoundThemesEnabled = region.SoundThemesEnabled;
    return *this;
}

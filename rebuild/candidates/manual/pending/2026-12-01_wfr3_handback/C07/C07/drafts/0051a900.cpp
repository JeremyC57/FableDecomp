// CRegion::CRegion(const CRegion&) -- member-wise copy construction; the counted region-def pointer gains a reference
// Leaf: ??0CRegion@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051A900, 166 bytes.
// Callees: vector<long> copy ctor 0x00514160, CCharString copy ctor 0x0099EC30, map<CCharString,C2DVector> copy ctor 0x00518E80.
// Names (wfr3 C07): moved off the row-local CRegion / CRetailVector / CRetailMap / CDefPointer models onto engine/CRegion.h
//   (FABLE_RETAIL_CREGION + FABLE_RETAIL_CREGION_LOADBINARY: Ego_r.pdb members at the retail STLport offsets, sizeof 0x58, the
//   out-of-line copy constructor declared) and the STLport headers, the two container copies declared only as retail calls them
//   (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY, FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE), so the calls bind
//   ??0?$vector@JV?$allocator@J@std@@@std@@QAE@ABV01@@Z and
//   ??0?$map@VCCharString@@VC2DVector@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@@4@@std@@QAE@ABV01@@Z
//   (were ??0?$CRetailVector@J@@QAE@ABU0@@Z / ??0?$CRetailMap@VCCharString@@VC2DVector@@@@QAE@ABU0@@Z).
// Layout: Maps +0x00, VisMaps +0x0c, Name +0x18, DisplayName +0x1c, RegionDefName +0x20, PDef +0x24, MiniMapGraphic +0x28,
//   MiniMapScale +0x2c, MiniMapOffset +0x30, MiniMapRegionExitTextOffsets +0x38, WorldMapOffset +0x44, NameGraphicOffset +0x4c,
//   the three flags +0x54..+0x56 (engine/CRegion.h).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_LOADBINARY
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#include "engine/CRegion.h"

CRegion::CRegion(const CRegion& o)
    : Maps(o.Maps), VisMaps(o.VisMaps), Name(o.Name), DisplayName(o.DisplayName), RegionDefName(o.RegionDefName),
      PDef(o.PDef), MiniMapGraphic(o.MiniMapGraphic), MiniMapScale(o.MiniMapScale), MiniMapOffset(o.MiniMapOffset),
      MiniMapRegionExitTextOffsets(o.MiniMapRegionExitTextOffsets), WorldMapOffset(o.WorldMapOffset),
      NameGraphicOffset(o.NameGraphicOffset), AppearOnWorldMap(o.AppearOnWorldMap),
      CreatureGenerationEnabled(o.CreatureGenerationEnabled), SoundThemesEnabled(o.SoundThemesEnabled)
{
}

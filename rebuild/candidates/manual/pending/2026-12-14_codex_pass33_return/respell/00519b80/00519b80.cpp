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

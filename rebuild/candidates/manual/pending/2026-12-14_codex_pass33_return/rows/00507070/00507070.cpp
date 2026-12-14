#ifndef FABLE_TEST_VISIBILITY_MODEL
// Flags: /O2 /Oy /W3
// Leaf: ?BuildStaticMapGenerationVisibilityInfo@CWorldMap@@QAEXAAVCStaticMapGenerationVisibiilityInfo@@@Z
// Inline-budget: see the two long-vector copy sites in RESOLVED.tsv and the CArray opt-in.
#define FABLE_RETAIL_STATIC_MAP_VISIBILITY_PASS32
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBALDEF
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_PREGIONDEF
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_LONG_OVERFLOW_PASS30
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CDefPointer.h"
#include "engine/CMapInfo.h"
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CRegionDef.h"
#include "engine/CGlobalDef.h"
#include "engine/CStaticMapGenerationVisibiilityInfo.h"

extern bool GBuildRetailStaticMaps;
extern bool g_bEnableMapOptimisations;

#endif
void CWorldMap::BuildStaticMapGenerationVisibilityInfo(CStaticMapGenerationVisibiilityInfo& info)
{
    info.SeaBodies.clear();
    for (std::vector<CRegion>::iterator region = Regions.begin(); region != Regions.end(); ++region) {
        CDefPointer<const CRegionDef> def = region->GetPRegionDef();
        if (!def.IsNull() && def->HasSea) {
            CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc desc;
            desc.Identifier = region->GetName();
            const std::vector<long>& maps = region->GetMaps();
            for (std::vector<long>::const_iterator map = maps.begin(); map != maps.end(); ++map)
                desc.Maps.push_back(*map);
            std::vector<long> visible_maps = region->GetVisMaps();
            for (std::vector<long>::iterator visMap = visible_maps.begin(); visMap != visible_maps.end(); ++visMap)
                desc.Maps.push_back(*visMap);
            info.SeaBodies.push_back(desc);
        }
    }
    if (GBuildRetailStaticMaps)
        g_bEnableMapOptimisations = true;
    if (!g_bEnableMapOptimisations) {
        info.Maps.clear();
        return;
    }
    {
        info.EstimatedMaxCameraHeightAboveLandscape = Component.PeekDefinitionManager().PeekGlobalDef().StaticMapGenerationEstimatedMaxCameraHeightAboveLandscape;
        info.Maps.clear();
        info.Maps.resize(Maps.size());
        for (std::vector<CRegion>::iterator region = Regions.begin(); region != Regions.end(); ++region) {
            std::vector<long> visible_maps = region->GetVisMaps();
            const std::vector<long>& maps = region->GetMaps();
            for (std::vector<long>::const_iterator map = maps.begin(); map != maps.end(); ++map) {
                long mapNumber = *map;
                std::set<long> visible;
                if (Maps[mapNumber].LoadedOnPlayerProximity) {
                    for (std::vector<long>::const_iterator other = maps.begin(); other != maps.end(); ++other)
                        visible.insert(*other);
                    for (unsigned int i = 0; i < visible_maps.size(); ++i)
                        visible.insert(visible_maps[i]);
                }
                info.Maps[mapNumber].VisibleMaps = visible;
            }
        }
    }
}

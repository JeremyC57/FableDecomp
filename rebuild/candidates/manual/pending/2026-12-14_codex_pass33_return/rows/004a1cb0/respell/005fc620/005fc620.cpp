// Leaf: ?FindTeleports@CTCInventoryMap@@AAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CVECTORMAP_INLINE_CONST_LOWERBOUND
#define FABLE_RETAIL_STLP_VECTOR_LONG_CLEAR_OWNER_PASS32
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYMAP_FINDTELEPORTS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_TYPEACCESSORS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGMARKER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_FILLRENDERLISTS
#include "engine/CTCInventoryMap.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CRegion.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_InMap.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CTCTeleporter.h"
#include "fable_compiler.h"
#include "engine/CThingManager.h"
#include "engine/CThingMarker.h"

#ifndef FABLE_TEST_DECLARATIONS_005FC620
// The search filters to markers with the teleporter component before PeekTC.
// Record the region once for each linked map with an active teleporter.
void CTCInventoryMap::FindTeleports()
{
    TeleportRegions.clear();
    const CWorldMap& world_map = PeekWorld().PeekWorldMap();
    for (long region_index = 1; region_index <= NumRegions; ++region_index) {
        const CRegion& region = world_map.GetRegion(region_index);
        for (unsigned long i = 0; i < region.GetMaps().size(); ++i) {
            std::list<const CThingMarker*> markers;
            PeekWorld().PeekThingSearchTools().GetAllLeafThings<CThingMarker>(
                GFFilter_Bind2(CThingFilter_HasTC(TCI_TELEPORTER), CThingFilter_InMap(world_map, region.GetMaps()[i])), markers);
            for (std::list<const CThingMarker*>::iterator it = markers.begin(); it != markers.end(); ++it) {
                const CTCTeleporter* teleporter;
                (*it)->PeekTC(&teleporter);
                if (teleporter->IsActive()) {
                    TeleportRegions.push_back(region_index);
                    break;
                }
            }
        }
    }
}
inline __declspec(noinline) bool CThingFilter_HasTC::operator()(const CThing& thing) const
{
    return thing.HasTC(Type);
}

template void CThingSearchTools::GetAllLeafThings<CThingMarker, std::list<const CThingMarker*>, CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap> >(const CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>& filter,std::list<const CThingMarker*>& result) const;

inline __declspec(noinline) const std::list<CClass*>& CThingSearchTools::PeekTypeList(long type) const
{
    return ThingManager.GetTypeList(static_cast<unsigned char>(type));
}

#endif

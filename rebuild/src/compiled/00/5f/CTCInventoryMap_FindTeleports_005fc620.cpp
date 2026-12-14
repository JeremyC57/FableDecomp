// CTCInventoryMap::FindTeleports() -- rebuilds the list of regions that hold a teleport: for every region (1..count), every map linked to the region is searched for teleporter things (TC 0xDD) and the region index is recorded once when an enabled teleporter is found
// Naming wave 27 (family acc, DECISIONS_W26 D5): FindTeleports is private in both PDBs (AAE). Was public (QAE).
// Naming wave 26 (family vlong): the vector is STLport 4.6 std::vector<long, allocator<long> >; its grow-insert 0x00440990 is the
//   protected ?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z (size_type unsigned int; the
//   own row's spelling, c689 queue). Was CLongVector::_M_insert_overflow(..., const __false_type&, unsigned long, bool).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FC620, 528 bytes, plain `ret`. Speed TU (no pragmas; RTM `and esp,-8` frame).
// Callees: memmove 0x00BFEAE6 (inline STLport clear), CTCBase::PeekWorld() const 0x00686A80, CWorld slot 13 (+0x34)
//   PeekWorldMap, CWorldMap::GetRegion 0x004FC180, malloc 0x00BFEA0E / free 0x00BFEA14 (STLport list),
//   CThingSearchTools::GetAllThings<CThing, list, CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>> 0x00617780
//   (same-TU stand-in), vector<long>::_M_insert_overflow 0x00440990.
// Shape: the thing search goes through an inline CWorld::GetAllThings(filter, list&) wrapper (filters stored before
//   GetWorld, as UpdateRegionsCorrespondances 0x005FC0C0); the teleporter lookup is an inline getter with an uninitialised
//   result and a fully inlined const lower_bound; the push_back of the loop index passes the index's frame slot and the
//   thing walk breaks after the first enabled teleporter.
// Layout: local view -- CTCInventoryMap teleport region list vector<long> +0x208, region count +0x23C; CWorld +0x20
//   thing search tools (engine/CWorld.h); CRegion's linked-map vector<long> +0x00; teleporter (0xDD) enabled flag +0x10.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU stand-in for GetAllThings<CThing, list, CFilter_Bind2<HasTC, InMap>> 0x00617780: it appends through the out
//   list without writing or keeping its node word (retail keeps the list's node in esi and reuses the list's slot).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/004a1cb0/respell/005fc620 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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

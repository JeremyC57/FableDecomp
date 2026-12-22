// Leaf: ?FindTeleportsForActiveRegion@CTCInventoryMap@@AAEXXZ
// CTCInventoryMap::FindTeleportsForActiveRegion() -- rebuilds the teleport marker list for the active region: for every map linked to the region, every enabled teleporter (TC 0xDD) in that map contributes its position converted to the map's local coordinates
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: the local C2DCoordI removed too (engine/C3DVector.h includes engine/C2DCoordI.h, Ego_r TPI 0xa59e: public long X/Y, size 8).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local stand-in map class (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 004365b0: ?LowerBound@CInterfaceMap@@QBEPBUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FD1D0, 564 bytes, plain `ret`. Speed TU (no pragmas; RTM `and esp,-8` frame for the
//   8-byte filter/coordinate structs whose addresses are taken in the loop).
// Callees: CTCBase::PeekWorld() const 0x00686A80, CWorld slot 13 (+0x34) PeekWorldMap, CWorldMap::GetRegion 0x004FC180,
//   malloc 0x00BFEA0E / free 0x00BFEA14 (STLport list), CThingSearchTools::GetAllThings<CThing, list,
//   CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>> 0x00617780 (same-TU stand-in), LowerBound const 0x004365B0,
//   CThing::GetPos 0x004C73D0, __ftol2 0x00BFEA70, CWorldMap::ConvertWorldMapCoordsToLocalCoords 0x004FC3C0,
//   vector<C2DCoordI>::_M_insert_overflow 0x00618550.
// Layout: local view -- CTCInventoryMap teleport positions vector<C2DCoordI> +0x1E8 (12 bytes), ActiveRegionIndex +0x238
//   (landed sibling FindQuestsForActiveRegion 0x005FD0F0); CWorld +0x20 thing search tools (engine/CWorld.h); CRegion's
//   linked-map vector<long> +0x00; teleporter component (0xDD) enabled flag +0x10.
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
#define FABLE_RETAIL_CTCINVENTORYMAP_FINDTELEPORTSFORACTIVEREGION
#define FABLE_RETAIL_CWORLDMAP_CONVERTCOORDSTOLOCALBLOCK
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


void CTCInventoryMap::FindTeleportsForActiveRegion()
{
    ActiveRegionTeleportPositions.clear();
    if (ActiveRegionIndex > 0) {
        const CWorldMap& world_map = PeekWorld().PeekWorldMap();
        const CRegion& region = PeekWorld().PeekWorldMap().GetRegion(ActiveRegionIndex);
        for (unsigned long i = 0; i < region.GetMaps().size(); ++i) {
            std::list<const CThingMarker*> markers;
            PeekWorld().PeekThingSearchTools().GetAllLeafThings<CThingMarker>(
                GFFilter_Bind2(CThingFilter_HasTC(TCI_TELEPORTER), CThingFilter_InMap(world_map, region.GetMaps()[i])), markers);
            for (std::list<const CThingMarker*>::iterator it = markers.begin(); it != markers.end(); ++it) {
                const CTCTeleporter* teleporter;
                (*it)->PeekTC(&teleporter);
                if (teleporter->IsActive()) {
                    const C3DVector& pos = (*it)->GetPos();
                    C2DCoordI coord((long)pos.X, (long)pos.Y);
                    C2DCoordI local = world_map.ConvertWorldMapCoordsToLocalCoords(region.GetMaps()[i], coord);
                    ActiveRegionTeleportPositions.push_back(local);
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



// CThingSearchTools::GetAllThingsInRoughArea<CThing, std::vector<CThing*>, CFilter_Bind3<...> >(const C2DBoxI& area, const Filter& filter, std::vector<CThing*>& result) const
// Leaf: ??$GetAllThingsInRoughArea@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@V?$CFilter_Bind3@VCThingFilter_CanCollideOrInteractWithThing@@VCThingFilter_OverlappingSphere@@VCThingFilter_HasTC@@@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABV?$CFilter_Bind3@VCThingFilter_CanCollideOrInteractWithThing@@VCThingFilter_OverlappingSphere@@VCThingFilter_HasTC@@@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E60D0, 704 bytes, thiscall, `ret 0xc`.
// Name: Ego_r.pdb and FableWin.pdb, with T = CThing (not const). Caller: CTCPhysicsStandard::GetPossibleInteractedWithList 0x008E57D0. Was the stand-in class
//   CThingSearchTools_Calls. Filters in retail order: CanCollideOrInteractWithThing 0x006A8370, OverlappingSphere (expanded, GetBoundingInfo 0x006AF640),
//   HasTC 0x006A80A0. Other callees: 0x0049C6F0, 0x0049C700, std::vector<CThing*>::_M_insert_overflow 0x00436AC0, memmove 0x00BFEAE6.
// Shape: text of the landed twin 0x0075BC40 (Bind2 over the same T and container); its comments on the row-offset locals and the same-TU overflow body hold here.
#include "fable_compiler.h"
#include "engine/CTCMapwho.h"
#include "engine/CTCBase.h"
#define FABLE_RETAIL_CTCPHYSICSBASE_FLAT_GETBOUNDINGINFO
#include "engine/CTCPhysicsBase.h"
#include <stddef.h>
#include <new>
extern "C" void* __cdecl memmove(void*, const void*, size_t);   // 0x00BFEAE6
extern "C" void* __cdecl malloc(unsigned int);
extern "C" void __cdecl free(void*);
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE            // 0x00436AC0: its body is visible but out of line, so the pushed address does not escape
#include "stlport/fable_containers.h"
class CThing { public:
    unsigned char   _pad_0x00[0x60];
    CTCPhysicsBase* PTCPhysics;                                    // +0x60
    unsigned char   _pad_0x64[8];
    unsigned long ThingTypeFlags;                                  // +0x6c retail (PDB +0x7c)
    enum { ThingTypeMask = 0 };
};
template <class T> FABLE_FORCEINLINE bool IsThingOfType(const CThing* thing)
{
    unsigned long mask = T::ThingTypeMask;
    return (thing->ThingTypeFlags & mask) == mask;
}
#include "engine/C3DVector.h"
class C2DBoxI { public:
    long TLX, TLY, BRX, BRY;
    C2DBoxI() {}
    C2DBoxI(const C2DBoxI& v) : TLX(v.TLX), TLY(v.TLY), BRX(v.BRX), BRY(v.BRY) {}
    FABLE_FORCEINLINE long Width() const { return BRX - TLX; }
    FABLE_FORCEINLINE long Height() const { return BRY - TLY; }
};
struct CMapwhoNode { CTCMapwho* PMapwho; CMapwhoNode* PNext; CMapwhoNode* PPrevious; CThingMapCell* PCell; };
struct CThingMapCell { CMapwhoNode* PFirstNode; };
struct CThingMapManager;
class CThingManager;
class CWorldMap;
namespace NThingMap {
class C2DExtentsI { public: long X, Y; };
class CMapwhoLevelInfo { public: long Size; C2DExtentsI Extents; long ScaleShift; long NoThings; };
class CThingMap { public:
    long _padding_;                                                // +0x00
    std::vector<CMapwhoLevelInfo> MapwhoLevelInfo;                 // +0x04
    CThingMapManager* Manager;                                     // +0x10
    std::vector<std::vector<CThingMapCell> > Cells;                // +0x14
    C2DBoxI Area;                                                  // +0x20
    long NoThings;                                                 // +0x30
};
extern long MaxLayers;                                      // 0x013BA848 // agentNF16: NThingMap::MaxLayers 0x013BA848 (?MaxLayers@NThingMap@@3JA; shared engine/NThingMap_CThingMap.h)
}
// Name fix (NF100, round 9, q11463 / q11282): the layer table is NThingMap::LayerInfo (Ego_d.pdb data symbol ?LayerInfo@NThingMap@@3QBVCLayerInfo@1@B, retail 0x0137DAD8;
//   element NThingMap::CLayerInfo, Ego_r.pdb 16 bytes, ScaleShift +4), declared by engine/NThingMap_CThingMap.h (opt-in FABLE_RETAIL_NTHINGMAP_LAYERINFO_ONLY:
//   the table alone, beside this row's local NThingMap model). It was the global stand-in ?LayerInfo_0137dad8@@3PAUCLayerInfo@@A.
#define FABLE_RETAIL_NTHINGMAP_LAYERINFO_ONLY
#include "engine/NThingMap_CThingMap.h"
class CThingFilter_CanCollideOrInteractWithThing { public:
    CTCPhysicsBase* TCPhysics;                                     // +0x00
    bool ExcludeCreatures;                                         // +0x04
    bool operator()(const CThing&) const;                          // 0x006A8370
};
class CThingFilter_OverlappingSphere { public:
    C3DVector SpherePos;                                           // +0x00
    float Radius;                                                  // +0x0C
    FABLE_FORCEINLINE bool operator()(const CThing& thing) const
    {
        C3DVector centre;
        float radius;
        thing.PTCPhysics->GetBoundingInfo(centre, radius);         // 0x006AF640
        float x = centre.X - SpherePos.X, y = centre.Y - SpherePos.Y, z = centre.Z - SpherePos.Z;
        float r = radius + Radius;
        return z * z + y * y + x * x < r * r;
    }
};
class CThingFilter_HasTC { public:
    long Type;                                                     // +0x00
    bool operator()(const CThing&) const;                          // 0x006A80A0
};
template <class TFilter1, class TFilter2, class TFilter3> class CFilter_Bind3 { public:
    TFilter1* F1;                                                  // +0x00
    TFilter2* F2;                                                  // +0x04
    TFilter3* F3;                                                  // +0x08
    template <class T> FABLE_FORCEINLINE bool operator()(const T& p) const { return (*this->F1)(p) && (*this->F2)(p) && (*this->F3)(p); }
};
class CThingSearchTools {
public:
    // Name fix (NF103, round 10): the rough-area search statics are CThingSearchTools members (Ego_d.pdb ?NoLookups@CThingSearchTools@@2KA
    //   0x013B89A8, ?NoThingsScanned@CThingSearchTools@@2KA 0x013B89AC, ?SearchID@CThingSearchTools@@2KA 0x013B89B0; the shared header's retail
    //   branch declares them so), declared in place in this row's existing local model. They were the global stand-in ?SearchCount_013b89a8@@3JA / ?SearchWork_013b89ac@@3JA / ?SearchID_013b89b0@@3KA.
    static unsigned long NoLookups, NoThingsScanned, SearchID;
    template <class T, class TContainer, class TFilter>
    void GetAllThingsInRoughArea(const C2DBoxI& area, const TFilter& filter, TContainer& result) const;
protected:
    void GetAllThingMapsInArea(const C2DBoxI& area, std::vector<NThingMap::CThingMap*>& maps) const;        // 0x0049C6F0
    C2DBoxI ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap& map, const C2DBoxI& area) const; // 0x0049C700
    FABLE_FORCEINLINE C2DBoxI GetMapwhoArea(const NThingMap::CThingMap&, long layer, const C2DBoxI& box) const
    {
        long shift = NThingMap::LayerInfo[layer].ScaleShift;
        C2DBoxI out;
        out.TLX = box.TLX >> shift; out.TLY = box.TLY >> shift;
        out.BRX = ((box.BRX - 1) >> shift) + 1; out.BRY = ((box.BRY - 1) >> shift) + 1;
        return out;
    }
public:
    CWorldMap* WorldMap;                                           // +0x00
    CThingMapManager* PThingMapManager;                            // +0x04
    CThingManager* ThingManager;                                   // +0x08
    mutable std::vector<NThingMap::CThingMap*> AreaMaps;           // +0x0c
};
template <class T, class TContainer, class TFilter>
void CThingSearchTools::GetAllThingsInRoughArea(const C2DBoxI& area, const TFilter& filter, TContainer& result) const
{
    GetAllThingMapsInArea(area, AreaMaps);
    ++NoLookups; NoThingsScanned = 0; ++SearchID;
    for (std::vector<NThingMap::CThingMap*>::iterator m = AreaMaps.begin(); m != AreaMaps.end(); ++m) {
        NThingMap::CThingMap* map = *m;
        C2DBoxI bounds = ClipAndConvertWorldMapAreaToLocalArea(*map, area);
        for (long layer = 0; layer < NThingMap::MaxLayers; ++layer) {
            C2DBoxI scaled = GetMapwhoArea(*map, layer, bounds);
            if (scaled.Width() != 0 && scaled.Height() != 0) {
                long y = scaled.TLY;
                if (y < scaled.BRY) {
                    long offset = (unsigned char)layer * sizeof(NThingMap::CMapwhoLevelInfo);
                    long cellsOffset = (unsigned char)layer * sizeof(std::vector<CThingMapCell>);
                    for (; y < scaled.BRY; ++y) {
                        long rowWidth = ((NThingMap::CMapwhoLevelInfo*)((char*)&*map->MapwhoLevelInfo.begin() + offset))->Extents.X;
                        std::vector<CThingMapCell>& rowCells = *(std::vector<CThingMapCell>*)((char*)&*map->Cells.begin() + cellsOffset);
                        CThingMapCell* cell = &rowCells[y * rowWidth + scaled.TLX];
                        for (long x = scaled.TLX; x < scaled.BRX; ++x, ++cell) {
                            for (CMapwhoNode* node = cell->PFirstNode; node; node = node->PNext) {
                                CTCMapwho* who = node->PMapwho;
                                if (who->SearchID < SearchID) {
                                    who->SearchID = SearchID;
                                    CThing* thing = ((CTCBase*)who)->ParentThing;
                                    if (IsThingOfType<CThing>(thing)) {
                                        CThing* typed = thing;
                                        if (filter(*typed)) result.push_back(typed);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    AreaMaps.clear();
}
template void CThingSearchTools::GetAllThingsInRoughArea<CThing, std::vector<CThing*>, CFilter_Bind3<CThingFilter_CanCollideOrInteractWithThing, CThingFilter_OverlappingSphere, CThingFilter_HasTC> >(
    const C2DBoxI&, const CFilter_Bind3<CThingFilter_CanCollideOrInteractWithThing, CThingFilter_OverlappingSphere, CThingFilter_HasTC>&, std::vector<CThing*>&) const;

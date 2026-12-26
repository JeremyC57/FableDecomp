// CRegionMinimap::InitialiseRegionMinimapSize(const CWorldMap& world_map, const CRegion& region) -- grow the region map box by every loaded map of the region
// Leaf: ?InitialiseRegionMinimapSize@CRegionMinimap@@QAEXABVCWorldMap@@ABVCRegion@@@Z
// Retail: Fable.exe @ 0x0066CC40. The name is the PDBs'; was CRegionMinimap_Methods::InitialiseRegionMinimapSize(CWorldMap*, CRegion*).
// Callees: vector<long> copy constructor 0x00514160 (a copy of CRegion::Maps, the first member of CRegion), CWorldMap virtual slots 10 (+0x28)
//   IsMapLoaded and 19 (+0x4C) PeekMap (engine/CWorldMap.h), CRegionMinimap::SetRegionMapExtents 0x0066C630, free 0x00BFEA14 (~vector).
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREGION
#include "stlport/fable_containers.h"
#include "engine/CRegion.h"
#define FABLE_RETAIL_CREGIONMINIMAP_SETEXTENTS_DECL
#include "engine/CRegionMinimap.h"  // retyped onto the PDB layout; byte parity re-verified
class CMap;

class CWorldMap { public:                      // the two virtual slots used here, at +0x28 and +0x4C
    virtual void  s0();  virtual void s1();  virtual void s2();  virtual void s3();
    virtual void  s4();  virtual void s5();  virtual void s6();  virtual void s7();
    virtual void  s8();  virtual void s9();
    virtual bool  IsMapLoaded(long map_id) const;      // slot 10  (+0x28)
    virtual void  s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void  s15(); virtual void s16(); virtual void s17(); virtual void s18();
    virtual const CMap& PeekMap(long map_id) const;    // slot 19  (+0x4C)
};

void CRegionMinimap::InitialiseRegionMinimapSize(const CWorldMap& world_map, const CRegion& region)
{
    std::vector<long> maps(region.GetMaps());
    long count = maps.size();
    for (long i = 0; i < count; ++i) {
        long map_id = maps[i];
        if (world_map.IsMapLoaded(map_id))
            SetRegionMapExtents(world_map.PeekMap(map_id));
    }
}

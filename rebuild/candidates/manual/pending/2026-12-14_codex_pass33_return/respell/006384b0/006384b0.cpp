// 006384b0 NThingMap::CThingMapManager::GetAllActiveThingMapsInArea
// Leaf: ?GetAllActiveThingMapsInArea@CThingMapManager@NThingMap@@QBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@@Z
// Descriptive: one-source:caller. 00639730 The frozen active-map manager at 006384b0 uses the two-argument map vector resize. The caller supplies a pointer by const reference and both donors also have the one-argument wrapper.
#define FABLE_RETAIL_MAP_VALIDATE
#define FABLE_RETAIL_CTHINGMAPMANAGER_GETALLACTIVETHINGMAPSINAREA
#define FABLE_RETAIL_C2DBOXI_OVERLAPPING
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
#define FABLE_RETAIL_CTHINGMAPMANAGER
#include "rebuild_abi.h"
#include <stdlib.h>
#include "engine/CThingMapManager.h"

inline const C2DBoxI& NThingMap::CThingMap::GetArea() const { return Area; }

inline bool C2DBoxI::Overlapping(const C2DBoxI& other) const
{
    return abs((TLX + (BRX - TLX) / 2) - (other.TLX + (other.BRX - other.TLX) / 2)) <= (BRX - TLX) / 2 + (other.BRX - other.TLX) / 2
        && abs((TLY + (BRY - TLY) / 2) - (other.TLY + (other.BRY - other.TLY) / 2)) <= (BRY - TLY) / 2 + (other.BRY - other.TLY) / 2;
}

namespace NThingMap {

void CThingMapManager::GetAllActiveThingMapsInArea(const C2DBoxI& area, std::vector<CThingMap*>& maps) const
{
    maps.resize(0);
    for (CArray<CThingMapInfo*>::const_iterator it = ActiveThingMaps.begin(); it != ActiveThingMaps.end(); ++it) {
        CThingMapInfo* info = *it;
        if (info->PThingMap->GetArea().Overlapping(area))
            maps.push_back(info->PThingMap);
    }
}

}

// std::vector<NThingMap::CThingMapManager::CThingMapInfo>::erase(iterator first, iterator last) -- move the tail down with the counted copy, set the finish, return first
// Leaf: ?erase@?$vector@VCThingMapInfo@CThingMapManager@NThingMap@@V?$allocator@VCThingMapInfo@CThingMapManager@NThingMap@@@std@@@std@@QAEPAVCThingMapInfo@CThingMapManager@NThingMap@@PAV345@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00639050, 59 bytes, thiscall `ret 8`.
// Identity: called by std::vector<NThingMap::CThingMapManager::CThingMapInfo>::resize(n) 0x00639810, which fixes the element.
// Form: the STLport 4.6 body of stlport/fable_containers.h.
#define FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
#define FABLE_RETAIL_MAP_VALIDATE
#define FABLE_RETAIL_CTHINGMAPMANAGER
#include "engine/CThingMapManager.h"
namespace {   // Fidelity: scaffolding, not retail: the element type is protected, so a derived class makes VC7.1 emit the row's member. Never called.
class CEmitErase : public NThingMap::CThingMapManager {
public:
    void Erase(CThingMapInfo* first, CThingMapInfo* last);
};
void CEmitErase::Erase(CThingMapInfo* first, CThingMapInfo* last)
{
    ThingMaps.erase(first, last);
}
}

// The atexit destructor of the static heap LOCAL_HEAP_CEngineLightingManager__ManagerShadowedSpotLight (CDynamicObjectHeap<56, 16> at
// 0x01437450; dynamic initializer 0x01224780): the inline ~CDynamicObjectHeap (own vftable store, Release() 0x00B48E10), then
// ~CDynamicObjectHeapBase 0x00F36C90 as the tail jump.
// Leaf: ?ClearCachedDefs@@YIXXZ
// wfb1 (2026-12-01): was AutoTinyFieldMethodsTarget methods on a stand-in object with the vftable typed in as a number. The object:
// Ego_d.pdb PUB32 ?LOCAL_HEAP_CEngineLightingManager__ManagerShadowedSpotLight@@3V?$CDynamicObjectHeap@$0DI@$0BA@@@A (the table line of
// the initializer row 0x01224780).
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
#include "engine/CDynamicObjectHeap.h"
extern CDynamicObjectHeap<56, 16> LOCAL_HEAP_CEngineLightingManager__ManagerShadowedSpotLight;   // 0x01437450
void __fastcall ClearCachedDefs()
{
    LOCAL_HEAP_CEngineLightingManager__ManagerShadowedSpotLight.~CDynamicObjectHeap();
}

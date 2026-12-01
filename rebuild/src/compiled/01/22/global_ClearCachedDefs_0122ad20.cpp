// `dynamic atexit destructor for 'LOCAL_HEAP_CEngineLightingManager__ManagerLocalLight''() -- the inline ~CDynamicObjectHeap<72, 16> on the static
//   heap 0x01436FB0: its vftable 0x012A20F0, Release() 0x00B48D40, then ~CDynamicObjectHeapBase 0x00F36C90 as the tail jump
// Leaf: ?ClearCachedDefs@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122AD20, 30 bytes (+ int3 padding), registered with atexit by the heap's dynamic initializer
//   0x01224730: `mov ecx,offset heap ; mov [heap],offset vtable ; call Release ; mov ecx,offset heap ; jmp ~CDynamicObjectHeapBase`.
// Identity: Ego_r.pdb + FableWin.pdb `dynamic atexit destructor for 'LOCAL_HEAP_CEngineLightingManager__ManagerLocalLight''; the static is
//   ?LOCAL_HEAP_CEngineLightingManager__ManagerLocalLight@@3V?$CDynamicObjectHeap@$0EI@$0BA@@@A (Ego_d name set; defined by the landed
//   initializer row 0x01224730) and the vftable ??_7?$CDynamicObjectHeap@$0EI@$0BA@@@6B@ (Ego_d name set). The catalog's
//   "CTCInventoryItem::ClearCachedDefs" label and the self are the landed stand-in (a compiler-generated static function in retail, `_$E2`
//   of the initializer's TU: T3).
// wfb1 / wfh4 F-WB1-HEAP (2026-12-01): was a stand-in struct storing the vftable address as a number; now the engine header's class and its
//   inline destructor (FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE), expanded on the global as retail's function does.
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
#include "engine/CDynamicObjectHeap.h"

extern CDynamicObjectHeap<72, 16> LOCAL_HEAP_CEngineLightingManager__ManagerLocalLight;   // 0x01436FB0

void __fastcall ClearCachedDefs()
{
    LOCAL_HEAP_CEngineLightingManager__ManagerLocalLight.~CDynamicObjectHeap();
}

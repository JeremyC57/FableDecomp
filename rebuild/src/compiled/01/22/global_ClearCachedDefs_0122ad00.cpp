// `dynamic atexit destructor for 'LOCAL_HEAP_CEngineLightingManager__LightElementLink''() -- the inline ~CDynamicObjectHeap<12, 16> on the static
//   heap 0x01436ED0: its vftable 0x012A20E4, Release() 0x00B48C70, then ~CDynamicObjectHeapBase 0x00F36C90 as the tail jump
// Leaf: ?ClearCachedDefs@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122AD00, 30 bytes (+ int3 padding), registered with atexit by the heap's dynamic initializer
//   0x012246E0: `mov ecx,offset heap ; mov [heap],offset vtable ; call Release ; mov ecx,offset heap ; jmp ~CDynamicObjectHeapBase`.
// Identity: Ego_r.pdb + FableWin.pdb `dynamic atexit destructor for 'LOCAL_HEAP_CEngineLightingManager__LightElementLink''; the static is
//   ?LOCAL_HEAP_CEngineLightingManager__LightElementLink@@3V?$CDynamicObjectHeap@$0M@$0BA@@@A (Ego_d name set; defined by the landed
//   initializer row 0x012246E0) and the vftable ??_7?$CDynamicObjectHeap@$0M@$0BA@@@6B@ (Ego_d name set). The catalog's
//   "CTCInventoryItem::ClearCachedDefs" label and the self are the landed stand-in (a compiler-generated static function in retail, `_$E2`
//   of the initializer's TU: T3).
// wfb1 / wfh4 F-WB1-HEAP (2026-12-01): was a stand-in struct storing the vftable address as a number; now the engine header's class and its
//   inline destructor (FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE), expanded on the global as retail's function does.
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
#include "engine/CDynamicObjectHeap.h"

extern CDynamicObjectHeap<12, 16> LOCAL_HEAP_CEngineLightingManager__LightElementLink;   // 0x01436ED0

void __fastcall ClearCachedDefs()
{
    LOCAL_HEAP_CEngineLightingManager__LightElementLink.~CDynamicObjectHeap();
}

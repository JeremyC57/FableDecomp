// `dynamic atexit destructor for 'LOCAL_HEAP_CRandomAcceleration''() -- the inline ~CDynamicObjectHeap<24, 853> on the static heap 0x013D2E38:
//   its vftable 0x0129F638, Release() 0x00AF8780, then ~CDynamicObjectHeapBase 0x00F36C90 as the tail jump
// Leaf: ?ClearCachedDefs@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122AC70, 30 bytes, registered with atexit by the heap's dynamic initializer 0x012244F0.
// Identity: Ego_r.pdb + FableWin.pdb `dynamic atexit destructor for 'LOCAL_HEAP_CRandomAcceleration''; the catalog's
//   "CTCInventoryItem::ClearCachedDefs" label and the self are the landed stand-in (a compiler-generated static function in retail: T3).
//   The vftable is ??_7?$CDynamicObjectHeap@$0BI@$0DFF@@@6B@ (Ego_d name set).
// wfb1 / wfh4 F-WB1-HEAP (2026-12-01): was AutoTinyFieldMethodsTarget methods on a stand-in object with the vftable typed in as a number;
//   now the engine header's class and its inline destructor (FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE), expanded on the global.
//   The heap is bound by its landed spelling LOCAL_HEAP_CRandomAcceleration (the operator delete row 0x00AF8620). Its Ego_d name is
//   LOCAL_HEAP_CRandomAcceleration (?LOCAL_HEAP_CRandomAcceleration@@3V?$CDynamicObjectHeap@$0BI@$0DFF@@@A): the datum's binders respell together
//   (NAME_FIXES, PRIORITY).
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
#include "engine/CDynamicObjectHeap.h"
extern CDynamicObjectHeap<24, 853> LOCAL_HEAP_CRandomAcceleration;   // 0x013D2E38
void __fastcall ClearCachedDefs()
{
    LOCAL_HEAP_CRandomAcceleration.~CDynamicObjectHeap();
}

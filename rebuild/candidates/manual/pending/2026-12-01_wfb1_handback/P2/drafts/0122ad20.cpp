// `dynamic atexit destructor for 'LOCAL_HEAP_CEngineLightingManager__ManagerLocalLight''() -- compiler-generated: the static heap's destructor expanded in place (the class's own vtable, Release(), then the base destructor)
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122AD20, 30 bytes (+ int3 padding), cdecl, tail jump:
//   `mov ecx,offset heap ; mov [heap],offset vtable 0x012A20F0 ; call Release 0x00B48D40 ; mov ecx,offset heap ; jmp ~CDynamicObjectHeapBase 0x00F36C90`.
// Identity: Ego_r.pdb + FableWin.pdb `dynamic atexit destructor for 'LOCAL_HEAP_CEngineLightingManager__ManagerLocalLight''; the static is
//   ?LOCAL_HEAP_CEngineLightingManager__ManagerLocalLight@@3V?$CDynamicObjectHeap@$0EI@$0BA@@@A (Ego_d name set; its dynamic initializer is the
//   landed 0x01224730, the same TU), and the vtable ??_7?$CDynamicObjectHeap@$0EI@$0BA@@@6B@ (Ego_d name set). The catalog's
//   CTCInventoryItem::ClearCachedDefs label is propagated.
// wfb1 (2026-12-01): was a free stand-in (?ClearCachedDefs@@YIXXZ, a name six addresses shared) storing the vtable address typed as a number
//   (purity grade baked_address). The function has no source of its own: it is what VC7.1 emits for the static's definition, so the row is
//   that definition on engine/CDynamicObjectHeap.h (FABLE_RETAIL_CDYNAMICOBJECTHEAP_INLINE_CTOR_DTOR: the inline constructor and destructor).
//   `_$E1` in this object is the dynamic initializer (retail 0x01224730), `_$E2` this destructor.
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_INLINE_CTOR_DTOR
#include "engine/CDynamicObjectHeap.h"

CDynamicObjectHeap<72, 16> LOCAL_HEAP_CEngineLightingManager__ManagerLocalLight(true);

// The atexit destructor of the static heap LOCAL_HEAP_CRandomAcceleration (CDynamicObjectHeap<24, 853> at 0x013D2E38; dynamic initializer
// 0x012244F0): the inline ~CDynamicObjectHeap (own vftable store, Release() 0x00AF8780), then ~CDynamicObjectHeapBase 0x00F36C90 as the tail jump.
// Leaf: ?ClearCachedDefs@@YIXXZ
// wfb1 (2026-12-01): was AutoTinyFieldMethodsTarget methods on a stand-in object with the vftable typed in as a number. The object:
// Ego_d.pdb PUB32 ?LOCAL_HEAP_CRandomAcceleration@@3V?$CDynamicObjectHeap@$0BI@$0DFF@@@A (one PDB; the only heap of this type in that set,
// and retail builds exactly one: vftable 0x0129F638 is stored by one initializer and one atexit destructor).
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
#include "engine/CDynamicObjectHeap.h"
extern CDynamicObjectHeap<24, 853> LOCAL_HEAP_CRandomAcceleration;   // 0x013D2E38
void __fastcall ClearCachedDefs()
{
    LOCAL_HEAP_CRandomAcceleration.~CDynamicObjectHeap();
}

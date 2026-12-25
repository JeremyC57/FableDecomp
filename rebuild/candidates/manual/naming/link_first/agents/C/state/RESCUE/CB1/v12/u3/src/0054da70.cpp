// NUISystem::CFrontEndList::`scalar deleting destructor'(unsigned int flags) -- run the (empty) CFrontEndList destructor and free the control when bit 0
//   is set.
// Leaf: ??_GCFrontEndList@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054DA70, 50 bytes, thiscall, `ret 4`.
// Identity (proven): it stores CFrontEndList's three vtables 0x01249224 / 0x012491FC / 0x012491F4 (RTTI .?AVCFrontEndList@NUISystem@@; the CUIInterface,
//   CObserver and CActionParam sub-objects at +0, +4, +0x18) and calls NUISystem::CList::~CList 0x0053B7F0; it is slot 0 of the primary vtable and the
//   target of the two this-adjusting thunks just before it.
// Callees: NUISystem::CList::~CList() 0x0053B7F0, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CLISTSTATE_STRUCT
#include "engine/NUISystem_CFrontEndList.h"
namespace NUISystem {
// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks
void DestroyOne(CFrontEndList* component)
{
    component->CFrontEndList::~CFrontEndList();
}
}

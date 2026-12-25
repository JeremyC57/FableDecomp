// NUISystem::CFrontEndList::CFrontEndList(long defIndex) -- construct from a def index: the base constructor with it, then the class's own three vptrs.
// Leaf: ??0CFrontEndList@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054C3A0, 39 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity (proven): NUISystem::CFrontEndList::CFrontEndList(long defIndex); evidence: CManager::CreateComponent(long) 0x0041D21B news 0x1FC bytes and
//   constructs them with its def index; the stored vtables 0x01249224 / 0x012491FC / 0x012491F4 are CFrontEndList's (RTTI: CFrontEndList -> CList ->
//   CChangingStateComponent -> CComponent), the base call is CList(long) 0x0053B63E (which stores CList's vtables 0x012462E4..).
// Label: the manifest's "CComponentContainer" is propagated (family J097: five 39-byte forwarding constructors of different component classes; retail
//   has no identical-code folding).
// Callees: NUISystem::CList::CList(long) 0x0053B63E.
// Shape: the base constructor, then the class's three vptrs (primary +0, CObserver +4, CActionParam +0x18); the class adds no members.
// Layout: retail RTTI bases CUIInterface @0, CObserver @4 (vptr, the 12-byte STLport EventsToObserve set, PreventObservation: engine/CObserver.h's 0x14
//   bytes), CActionParam @0x18 (vptr, ActionParamType).
#define FABLE_RETAIL_CLISTSTATE_STRUCT
#include "engine/NUISystem_CFrontEndList.h"
namespace NUISystem {
CFrontEndList::CFrontEndList(long def)
    : CList(def)
{
}
}

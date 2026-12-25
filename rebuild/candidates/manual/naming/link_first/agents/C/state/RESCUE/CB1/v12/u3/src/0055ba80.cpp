// NUISystem::CHoverable::CHoverable(const CHoverable& other) -- copy constructor: copy the changing-state component base, start a fresh hoverable (not
//   hovered, no hover/unhover action lists) and register its observer with the UI manager.
// Leaf: ??0CHoverable@NUISystem@@QAE@ABV01@@Z
// Retail: Fable.exe @ 0x0055BA80, 82 bytes, thiscall `ret 4`.
// Identity (proven): stores CHoverable's three vtables 0x0124BFB4 / 0x0124BF90 / 0x0124BF88 (RTTI NUISystem::CHoverable, direct base
//   CChangingStateComponent) after CChangingStateComponent's copy constructor 0x0052CCA0; Ego_r.pdb holds exactly two CHoverable constructors, (long) =
//   0x0055BA20 (landed, same body over the (long) base 0x0052CC50) and this one; the CClickable copy constructor 0x0055B4C0 calls it.
// Callees: CChangingStateComponent(const CChangingStateComponent&) 0x0052CCA0, NUISystem::CManager::GetInstance() 0x0041E5F2 (Ego_r.pdb
//   ?GetInstance@CManager@NUISystem@@SIPAV12@XZ: it lazily news the 0xD0-byte object whose ctor 0x0041E3F6 stores the CManager vtable 0x01230134), then
//   CObservable vtable slot 2 = AddObserver (0x0055CA40, landed).
// Shape: the CObserver subobject address (`lea edi,[esi+4]`) is formed before the vptr stores; the members are zeroed in declaration order; the manager
//   call ends the body.
// Layout: retail CChangingStateComponent is 0x15C bytes.
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR
#include "engine/NUISystem_CClickable.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
CHoverable::CHoverable(const CHoverable& other)
    : CChangingStateComponent(other)
    , StateBeforeHovered(0)
    , WasHovered(false)
    , PActionsOnHovered(0)
    , PActionsOnUnhovered(0)
{
    CManager::GetInstance()->AddObserver(this);
}
}

// NUISystem::CHoverable::CHoverable(long owner) -- the CChangingStateComponent base (0x0052CC50), the three vtables (0x0124BFB4 / 0x0124BF90 /
//   0x0124BF88), the members at +0x15c..+0x168 cleared, then the front-end manager (GetInstance @ 0x0041E5F2, `__fastcall`) registers this component's
//   first interface (+4) through its virtual slot 2.
// Leaf: ??0CHoverable@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055BA20, length 96 bytes.
// Shape: the interface address in edi before the vtable stores, `mov eax,esi`, `ret 4`.
#include "engine/NUISystem_CClickable.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
CHoverable::CHoverable(long def)
    : CChangingStateComponent(def)
    , StateBeforeHovered(0)
    , WasHovered(false)
    , PActionsOnHovered(0)
    , PActionsOnUnhovered(0)
{
    CManager::GetInstance()->AddObserver(this);
}
}

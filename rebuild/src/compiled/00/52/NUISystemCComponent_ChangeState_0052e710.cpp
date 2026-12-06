// NUISystem::CComponent::ChangeState(unsigned long) -- empty in CComponent (`ret 4`); state-changing components override it.
// Leaf: ?ChangeState@CComponent@NUISystem@@UAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052E710, 3 bytes, thiscall, `ret 4`.
// Name fix (agent DEF21, 2026-12-06; DEF20 slot-conflict follow-up): slot 48 of NUISystem::CComponent's vftable 0x0124608C (the only
//   reference to this address, rtti-vtables-full.tsv; no call site); engine/NUISystem_CComponent.h slot 48 is ChangeState(unsigned long)
//   (Ego_r + FableWin ?ChangeState@CComponent@NUISystem@@UAEXK@Z). Was the stand-in ?ChangeState@CComponent@@QAEXH@Z (row-local struct).
#include "engine/NUISystem_CComponent.h"
namespace NUISystem {
void CComponent::ChangeState(unsigned long)
{
}
}

// NUISystem::CComponent::ProcessChangeState() -- empty in CComponent (`ret`); state-changing components override it.
// Leaf: ?ProcessChangeState@CComponent@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052E840, 1 byte, thiscall, `ret`.
// Name fix (agent DEF21, 2026-12-06; DEF20 slot-conflict follow-up): slot 58 of NUISystem::CComponent's vftable 0x0124608C (the only
//   reference to this address, rtti-vtables-full.tsv; no call site); engine/NUISystem_CComponent.h slot 58 is ProcessChangeState()
//   (Ego_r + FableWin ?ProcessChangeState@CComponent@NUISystem@@UAEXXZ). Was the stand-in ?ProcessChangeState@CComponent@@QAEXXZ.
#include "engine/NUISystem_CComponent.h"
namespace NUISystem {
void CComponent::ProcessChangeState()
{
}
}

// NUISystem::CComponent::FakeChildDying(CComponent*) -- empty in CComponent (`ret 4`); containers override it.
// Leaf: ?FakeChildDying@CComponent@NUISystem@@UAEXPAV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052F140, 3 bytes, thiscall, `ret 4`.
// Name fix (agent DEF21, 2026-12-06; landing def20_cp NAME_FIXES): slot 89 of all 41 NUISystem::CComponent-derived vftables
//   (rtti-vtables-full.tsv: every reference to this address is slot 89, col_offset 0, so no other function folds here), the
//   CComponent vftable 0x0124608C included; engine/NUISystem_CComponent.h slot 89 is FakeChildDying(CComponent*) (Ego_r + FableWin
//   ?FakeChildDying@CComponent@NUISystem@@UAEXPAV12@@Z). Was the stand-in ?RemoveChild@CComponent@@QAEXH@Z (row-local struct).
#include "engine/NUISystem_CComponent.h"
namespace NUISystem {
void CComponent::FakeChildDying(CComponent*)
{
}
}

// NUISystem::CEditBox::ProcessEvent(EEvent event) -- while the edit box is active, a character event types the manager's last key into it (AddCharacter)
//   and a key event passes it to KeyPressed.
// Leaf: ?ProcessEvent@CEditBox@NUISystem@@UAEXW4EEvent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00540120, 92 bytes, `ret 4`; slot 1 of CEditBox's CObserver-in-CEditBox vtable 0x01246B64, so `this` is
//   the CObserver base at +4 and the primary-vtable calls go through `add esi,-4`.
// Identity (proven): rtti-vtables CEditBox 0x01246B64 slot 1; the primary vtable 0x01246B8C slots 145 / 146 are AddCharacter 0x0053FE50 / KeyPressed
//   0x00540320 (both landed or catalogued under those names).
// Callees: CManager::GetInstance 0x0041E5F2 (__fastcall), CManager slot 13 (+0x34) 0x0042D506 (the 16-bit key at +0xC0, as the landed CEditBox callers
//   name it GetKeyPressed), CEditBox::AddCharacter (slot 145, +0x244), KeyPressed (slot 146, +0x248).
// Layout: Ego_r.pdb CEditBox::Active +0x1B8, 0x40 lower in retail = +0x178 (+0x174 from the observer). Bases per RTTI: CChangingStateComponent ->
//   CComponent -> CUIInterface @0, CObserver @4 (CActionParam @0x18 omitted). Event values 0x22 / 0x21 are compared as is (their enumerator names are not
//   recovered).
#include "engine/NUISystem_CEditBox.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
void CEditBox::ProcessEvent(EEvent event)
{
    if (Active) {
        if (event == (EEvent)0x22)
            AddCharacter(CManager::GetInstance()->GetKeyPressed());
        else if (event == (EEvent)0x21)
            KeyPressed(CManager::GetInstance()->GetKeyPressed());
    }
}
}

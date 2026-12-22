// NUISystem::CFrontEndScreen::GetPAcceptButton() const -- PAcceptButton (+0x168)
// Leaf: ?GetPAcceptButton@CFrontEndScreen@NUISystem@@UBEPAVCComponent@2@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054E550, thiscall.
// Identity: slot 142 of the class's retail RTTI vftable 0x012497E4; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
#define FABLE_RETAIL_CFRONTENDSCREEN_MEMBERS
#define FABLE_RETAIL_CFRONTENDSCREEN_GETPACCEPTBUTTON
#include "engine/NUISystem_CFrontEndScreen.h"

NUISystem::CComponent* NUISystem::CFrontEndScreen::GetPAcceptButton() const
{
    return PAcceptButton;
}

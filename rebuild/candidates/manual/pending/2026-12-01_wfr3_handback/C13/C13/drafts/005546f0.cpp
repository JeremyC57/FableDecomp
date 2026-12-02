// Leaf: ?ProcessChangeState@CMorphingSprite@NUISystem@@MAEXXZ
// NUISystem::CMorphingSprite::ProcessChangeState() -- the CChangingStateComponent state change (0x0052C920), then, when the info of the target state (+0x148, virtual slot 135) has flag 8, the graphic index of that state (the map at +0x18c, operator[] @ 0x00553E60) is applied with the component's update time at +0x150 (virtual slot 151)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005546F0, length 72 bytes.
// Callees: NUISystem::CChangingStateComponent::ProcessChangeState @ 0x0052C920 (protected virtual, called qualified), this object's virtual slots
//   135 GetState(unsigned long) (+0x21c) and 151 ChangeGraphic(unsigned long, float) (+0x25c), GraphicIndices' operator[] @ 0x00553E60
//   (thiscall with the key by const reference, returning the mapped word's address). Vtable slot 58 of NUISystem::CMorphingSprite.
//   Shape: `this` in esi, the key's address in edi, `ret`.
// Header port (wfr3 C13, 2026-12-02): the row-local CChangingStateComponent (a global stand-in of NUISystem::CChangingStateComponent with a
//   non-virtual ProcessChangeState) and CMorphingSprite layout view are replaced by engine/NUISystem_CMorphingSprite.h (CSprite :
//   CChangingStateComponent; TargetState +0x148, UpdateTime +0x150, GraphicIndices +0x18c; CUIState::StateChangeFlag +0) so the base call is
//   the PDB ?ProcessChangeState@CChangingStateComponent@NUISystem@@MAEXXZ (Ego_r / FableWin).
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/NUISystem_CMorphingSprite.h"
#include "engine/NUISystem_CUIState.h"
namespace NUISystem {
void CMorphingSprite::ProcessChangeState()
{
    CChangingStateComponent::ProcessChangeState();
    if (GetState(TargetState)->StateChangeFlag & 8)
        ChangeGraphic(GraphicIndices[TargetState], UpdateTime);
}
}

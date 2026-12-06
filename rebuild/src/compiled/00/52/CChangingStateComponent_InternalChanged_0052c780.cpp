// NUISystem::CChangingStateComponent::InternalChanged() -- look up the target state (result unused) and report whether the position, zoom
//   and colour interpolations have all run their time
// Leaf: ?InternalChanged@CChangingStateComponent@NUISystem@@UAE_NXZ
// Retail 0x0052C780, 88 bytes. CChangingStateComponent vftable slot 138 (Ego_r + FableWin). Calls GetState(TargetState) (non-const
// overload, slot 135, +0x21C); compares PositionTimeElapsed / PositionTime (+0x98 / +0x9C), ZoomTimeElapsed / ZoomTime (+0xA0 / +0xA4),
// ColourTimeElapsed / ColourTime (+0xA8 / +0xAC). The && expression gives retail's `mov eax,1` / `xor eax,eax`.
// PRIORITY def20 (DEF19): was a row-local model (`long InternalChanged()`, QAE, global
//   namespace); now the shared engine/NUISystem_CChangingStateComponent.h.
#include "engine/NUISystem_CChangingStateComponent.h"
bool NUISystem::CChangingStateComponent::InternalChanged()
{
    GetState(TargetState);
    return PositionTimeElapsed >= PositionTime && ZoomTimeElapsed >= ZoomTime && ColourTimeElapsed >= ColourTime;
}

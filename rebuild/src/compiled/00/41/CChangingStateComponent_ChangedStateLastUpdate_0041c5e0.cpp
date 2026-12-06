// NUISystem::CChangingStateComponent::ChangedStateLastUpdate() -- true when ChangedState() differs from PreviousUpdateChanged and holds
// Leaf: ?ChangedStateLastUpdate@CChangingStateComponent@NUISystem@@UAE_NXZ
// Retail 0x0041C5E0, 44 bytes. CChangingStateComponent vftable slot 137 (Ego_r + FableWin). Calls ChangedState (slot 49, +0xC4)
// twice; PreviousUpdateChanged +0x154. The bool result is built as `mov eax,1` / `xor eax,eax` by VC7.1 from the && expression.
// PRIORITY def20 (DEF19): was a row-local model (`long ChangedStateLastUpdate()`, QAE, global
//   namespace); now the shared engine/NUISystem_CChangingStateComponent.h.
#include "engine/NUISystem_CChangingStateComponent.h"
bool NUISystem::CChangingStateComponent::ChangedStateLastUpdate()
{
    return PreviousUpdateChanged != ChangedState() && ChangedState();
}

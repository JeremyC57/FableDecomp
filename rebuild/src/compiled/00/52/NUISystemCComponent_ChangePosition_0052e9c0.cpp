// NUISystem::CComponent::ChangePosition(const C2DVector&, float, bool) -- set the target position; with a positive time start an
//   interpolation from the current position, else snap to it
// Leaf: ?ChangePosition@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z
// Retail 0x0052E9C0, ret 0Ch. CComponent vftable slot 31 (Ego_r + FableWin). Position +0x34, TargetPosition +0x3C, InitialPosition +0x44,
// PositionTimeElapsed +0x98, PositionTime +0x9C. PositionTime is stored first; the TargetPosition copy is written in each arm (VC hoists the
// common X store); the bool is never read.
// PRIORITY def20 (DEF19): was a row-local model (`CComponent::ChangePosition(const C2DVector&, float, long)`, QAE,
//   global namespace); now the shared engine/NUISystem_CComponent.h.
#include "engine/NUISystem_CComponent.h"
void NUISystem::CComponent::ChangePosition(const C2DVector& position, float time, bool)
{
    PositionTime = time;
    if (time > 0.0f) {
        TargetPosition = position;
        InitialPosition = Position;
        PositionTimeElapsed = 0.0f;
    } else {
        TargetPosition = position;
        InitialPosition = position;
        Position = position;
    }
}

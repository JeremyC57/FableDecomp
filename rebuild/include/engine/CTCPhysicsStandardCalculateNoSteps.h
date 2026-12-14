// CTCPhysicsStandard::CalculateNoStepsForStepBasedMovement(float speed, C3DVector& velocity_step, long& no_interaction_steps,
// long no_steps_already_performed) const -- the inline body: split a move longer than the step size into steps (scale the step vector
// down to one step, return the remaining step count); a short move is one step only if it is the first and non-negligible.
// Ego_r.pdb / FableWin.pdb ?CalculateNoStepsForStepBasedMovement@CTCPhysicsStandard@@IBEXMAAVC3DVector@@AAJJ@Z (protected const);
// retail 0x008E52F0 (128 bytes, `ret 10h`) is its out-of-line copy.
// Users (route R-LNK2005-HEADER, pass 33 kit g53, 2026-12-14): the owner row 0x008E52F0, which emits the out-of-line copy as a pick-any
// COMDAT, and Codex pass 33 row 0x008E5880 CTCPhysicsStandard::PerformStepBasedMovement, which expands the first call and calls the
// copy at the other two (retail CTCPhysicsStandard.cpp holds both functions).
// Globals: the step size 0x012786A8 (0.15f, landed descriptive ?g_fStepBasedMovementStepSize@@3MA) and ?DELTA_NOTIONAL_ZERO@@3MB 0x0129BA3C.
// Include after engine/CTCPhysicsStandard.h with FABLE_RETAIL_CTCPHYSICSSTANDARD_STEP_DISTANCE_PASS32 defined.
#ifndef FABLE_ENGINE_CTCPHYSICSSTANDARDCALCULATENOSTEPS_H
#define FABLE_ENGINE_CTCPHYSICSSTANDARDCALCULATENOSTEPS_H
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsStandard.h"
extern float g_fStepBasedMovementStepSize;      // 0x012786A8 (0.15)
extern const float DELTA_NOTIONAL_ZERO;         // 0x0129BA3C (1e-4)

inline void CTCPhysicsStandard::CalculateNoStepsForStepBasedMovement(float speed, C3DVector& velocity_step,
                                                                     long& no_interaction_steps, long no_steps_already_performed) const
{
    if (speed > g_fStepBasedMovementStepSize) {
        float fraction = g_fStepBasedMovementStepSize / speed;
        no_interaction_steps = (long)(1.0f / fraction - no_steps_already_performed);
        velocity_step *= fraction;
    } else if (no_steps_already_performed == 0 && speed > DELTA_NOTIONAL_ZERO) {
        no_interaction_steps = 1;
    } else {
        no_interaction_steps = 0;
    }
}

#endif // FABLE_ENGINE_CTCPHYSICSSTANDARDCALCULATENOSTEPS_H

// Leaf: ?CalculateNoStepsForStepBasedMovement@CTCPhysicsStandard@@IBEXMAAVC3DVector@@AAJJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_STEP_DISTANCE_PASS32
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsStandard.h"

inline void CTCPhysicsStandard::CalculateNoStepsForStepBasedMovement(float speed, C3DVector& velocity_step,
                                                             long& no_interaction_steps, long no_steps_already_performed) const
{
    const float PHYSICS_SINGLE_STEP_DISTANCE = 0.15f;
    if (speed > PHYSICS_SINGLE_STEP_DISTANCE) {
        float fraction = PHYSICS_SINGLE_STEP_DISTANCE / speed;
        no_interaction_steps = (long)(1.0f / fraction - no_steps_already_performed);
        velocity_step *= fraction;
    } else if (no_steps_already_performed == 0 && speed > DELTA_NOTIONAL_ZERO) {
        no_interaction_steps = 1;
    } else {
        no_interaction_steps = 0;
    }
}

// Reference this protected member so the owner and the inlined movement
// translation unit both supply selectable copies of the same function.
namespace {
struct StepAccess : CTCPhysicsStandard {
    using CTCPhysicsStandard::CalculateNoStepsForStepBasedMovement;
};
typedef void (StepAccess::*StepMember)(float,C3DVector&,long&,long) const;
template<StepMember member> struct ReferenceStep {
    static StepMember Get() { return member; }
};
template struct ReferenceStep<&StepAccess::CalculateNoStepsForStepBasedMovement>;
}

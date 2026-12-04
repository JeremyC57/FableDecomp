// Leaf: ?UpdateFacingDirection@CTCShotDefinitionBase@NThingShot@@MAEXXZ
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CThing.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"

// FableWin 01B4F100 computes this predicate in Y, X, Z order. Both retail
// sites inline it. Local linkage keeps their code from replacing a distinct
// out-of-line copy used by the collision translation unit.
static FABLE_FORCEINLINE bool IsNonZero(const C3DVector& vector)
{
    return vector.Y * vector.Y + vector.X * vector.X + vector.Z * vector.Z > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO;
}

void NThingShot::CTCShotDefinitionBase::UpdateFacingDirection()
{
    if (PShotDef->FaceMovementDirection) {
        CTCPhysicsBase* ptc_physics = GetParentThing().GetPhysicsTC();
        if (ptc_physics) {
            const C3DVector& last_pos = ptc_physics->GetLastPosition();
            const C3DVector& current_pos = ptc_physics->GetPosition();
            C3DVector forward = current_pos - last_pos;
            if (IsNonZero(forward)) {
                forward.AccurateNormalise();
                C3DVector right = forward.CrossWithUp();
                if (IsNonZero(right)) {
                    right.AccurateNormalise();
                    C3DVector up = right ^ forward;
                    up.AccurateNormalise();
                    ptc_physics->SetRHSet(CRightHandedSet(up, forward));
                }
            }
        }
    }
}
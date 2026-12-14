// Leaf: ?IsCurrentlyTurningViaAnimation@CTCLook@@QBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CLOOKDEF
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCANIMATIONCOMPLEX_FULL
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#include "engine/CTCAnimationComplex.h"
#include "engine/CTCLook.h"

bool CTCLook::IsCurrentlyTurningViaAnimation() const
{
    const CTCAnimationComplex* animation;
    ParentThing->PeekTC(TCI_ANIMATION, &animation);
    const CAnimSet& current = animation->PeekAnimation().PeekMainAnim();
    if (current.GetType() == 7 && !current.IsFinished())
        return true;

    return false;
}

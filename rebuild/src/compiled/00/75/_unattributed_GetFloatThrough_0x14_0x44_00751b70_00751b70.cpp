// CTCLook::GetAnimationTurningSpeedMultiplier() const -- the look definition's speed for turning by animation
// Leaf: ?GetAnimationTurningSpeedMultiplier@CTCLook@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00751B70, 7 bytes.
// Name: Ego_r.pdb and FableWin.pdb. Debug build: FableWin 0x025AD730.
// Every class but the ones named here comes from the shared headers.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_CLOOKDEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTCLook.h"

float CTCLook::GetAnimationTurningSpeedMultiplier() const
{
    return PDef->AnimationTurnSpeedMultiplier;
}

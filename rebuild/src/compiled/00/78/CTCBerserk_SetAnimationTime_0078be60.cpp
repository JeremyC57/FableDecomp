// CTCBerserk::SetAnimationTime(float) -- the length of the release animation in frames (ReleasedAnimationTimer, +0x1C).
// Leaf: ?SetAnimationTime@CTCBerserk@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0078BE60. Name: Ego_r.pdb and FableWin.pdb.
// Global: 0x01375550 is the protected static long CMainGameComponent::ConstantFPS, read through the inline static accessor GetConstantFPS() as retail
//   code outside the class does.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CTCBERSERK_HIT_EFFECT
#define FABLE_RETAIL_CTCBERSERK_SETANIMATIONTIME_DECL
#include "engine/CTCBerserk.h"
#include "engine/CMainGameComponent.h"

void CTCBerserk::SetAnimationTime(float seconds)
{
    ReleasedAnimationTimer = (float)CMainGameComponent::GetConstantFPS() * seconds;
}

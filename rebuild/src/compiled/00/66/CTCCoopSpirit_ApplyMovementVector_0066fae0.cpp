// CTCCoopSpirit::ApplyMovementVector(const C3DVector&) -- keeps the movement of this frame (MovementVector, +0x18).
// Leaf: ?ApplyMovementVector@CTCCoopSpirit@@QAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066FAE0. Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCOOPSPIRIT_INTERFACE
#define FABLE_RETAIL_CTCCOOPSPIRIT_SCORE_MOVEMENT_DECL
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCCoopSpirit.h"

void CTCCoopSpirit::ApplyMovementVector(const C3DVector& vector)
{
    MovementVector = vector;
}

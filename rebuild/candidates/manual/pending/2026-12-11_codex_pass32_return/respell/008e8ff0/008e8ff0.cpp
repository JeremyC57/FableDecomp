// Leaf: ?GetStrafingAnimationName@NCreatureMode@@YI?AVCCharString@@ABVCThing@@W4EMovementType@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CROSS_OPERATOR_PASS29
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR_CROSS_GROUP_LEADING_PRODUCTS
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/EMovementType.h"

#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_PEEKPLAYER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "engine/CThing.h"
#include "engine/CPlayer.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/EPlayerMode.h"
#define FABLE_RETAIL_NCREATUREMODE_STRAFING_NAME_PASS32
#define FABLE_RETAIL_NCREATUREMODE_STRAFING_NAME_VISIBLE_COPY_PASS32
#include "engine/NCreatureMode_CModeStrafe.h"

namespace NCreatureMode {
CCharString FABLE_FASTCALL GetStrafingAnimationName(const CThing& thing, EMovementType movementType)
{
    if (thing.GetType() == 2 && thing.PeekPlayer().GetCurrentMode() == PLAYER_MODE_USE_PROJECTILE_WEAPON)
        return CCharString("STRAFE_IDLE", -1);
    const CTCPhysicsBase* physics = thing.GetPhysicsTC();
    C3DVector movement = physics->GetPosition() - physics->GetLastPosition();
    C3DVector facing = physics->GetFacingVector();
    return GetStrafingAnimationName(movement, facing, movementType);
}
}

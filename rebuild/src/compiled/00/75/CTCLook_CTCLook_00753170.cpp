// CTCLook::CTCLook(CThing& thing) -- looks straight ahead, not turning; registers with the graphic appearance of the thing
// Leaf: ??0CTCLook@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00753170, 286 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, CTCGraphicAppearance::RegisterComponent 0x004BD390.
// Class tables: 0x01269744 and 0x012697B8; CAGraphicAppearanceComponent 0x0125A170.
// Global: 0x013BAD59, set after the first construction; its name is descriptive.
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_CLOOKDEF
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_REGISTERCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CTCLook.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

extern bool g_bLookConstructedOnce;                 // 0x013BAD59

CTCLook::CTCLook(CThing& thing)
    : CTCBase(thing), PParentCreature(0), RecoveryAngleToLookAtXY(0.0f), RecoveryAngleToLookAtYZ(0.0f), BodyAngleXY(0.0f), BodyAngleYZ(0.0f), HeadAngleRelToBodyXY(0.0f),
      HeadAngleRelToBodyYZ(0.0f), EyeAnglesRelToHeadXY(0.0f), EyeAnglesRelToHeadYZ(0.0f), LookTimer(0), UsingOldStyleTurning(false), TurningViaAnimationDisable(false),
      FractionOfTurningToAcceptEachFrame(1.0f), HeadTurnState(1), BodyTurnState(1), CanTurnBody(true), BodyVelocityXY(0.0f), BodyVelocityYZ(0.0f), HeadVelocityXY(0.0f),
      HeadVelocityYZ(0.0f), LookFlags(0x17), PosToLookAt(0.0f, 0.0f, 0.0f), EyeAnglesChanged(true), LeftEyePrimitive(0), RightEyePrimitive(0), PCurrentTurningAnim(0),
      TargetAcquired(false), CachedHeadPos(0.0f, 0.0f, 0.0f), HeadCacheTimer(0), OneFrameDelay(false), FirstTimeThrough(true)
{
    ParentThing->GetTCGraphicAppearance()->RegisterComponent(*this);
    if (ParentThing->GetTypeFlags() & 8)
        PParentCreature = (CThingCreatureBase*)&thing;
    if (!g_bLookConstructedOnce)
        g_bLookConstructedOnce = true;
}

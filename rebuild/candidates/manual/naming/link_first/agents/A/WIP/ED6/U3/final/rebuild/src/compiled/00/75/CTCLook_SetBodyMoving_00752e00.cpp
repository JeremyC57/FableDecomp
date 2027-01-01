// CTCLook::SetBodyMoving -- update body movement and facing state.
// Retail: 0x00752E00, 296 bytes; thiscall.
// Grade: VERIFIED_MATCH; see ROW.json and PROBES.md for verification or remaining residue.
// Leaf: ?SetBodyMoving@CTCLook@@AAEXXZ
// Flags: /d2inlT200
#define FABLE_RETAIL_CTCLOOK_TURNING_ANGLES_DECL
#define FABLE_RETAIL_CTCLOOK_SET_HEAD_LOOKING_PASS30
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CLOOKDEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/CTCLook.h"
#include "engine/CThingCreatureBase.h"
#include "engine/ThingAlive.h"
#include "engine/GFAngles.h"
#include "engine/CCreatureActionBase.h"
// The two callees with the text of their rows (0x00751E80, 0x007525C0): both are visible in this unit (the angle locals do not escape).
// The inner test of GetTurningAngles is the text of IsAbleToTurnDaBody 0x00751DA0 (written as a call, VC7.1 leaves C3DVector::operator!= out of line: 259 v 304
//   bytes). The range test is GFIsSignedAngleWithinRange (FableWin.pdb 0x01D9D9B0), inline through FABLE_RETAIL_CTCLOOK_SET_HEAD_LOOKING_PASS30.
inline bool CTCLook::GetTurningAngles(float& a,float& b)
{
 if(BodyTurnState&2) {
  if(!(IS_THING_ALIVE(PParentCreature) && PParentCreature->IsPerformingAnyAction() &&
       PParentCreature->PeekPCurrentAction()->IsPreventingLookTurning()) && !(BodyTurnState&8)) {
   CTCPhysicsBase* physics=GetParentThing().GetPhysicsTC();
   float current_angle=physics->GetFacingAngleXY();
   a=RecoveryAngleToLookAtXY;
   if(LookFlags&0x40) a=DirectionToLookIn.GetAngleXY();
   else if(physics->GetPosition()!=PosToLookAt) a=GFGetAngleXYTo(physics->GetPosition(),PosToLookAt);
   b=GFGetSignedAngleDifference(current_angle,a);
   return true;
  }
 }
 return false;
}
// Inline-budget: noinline on GetTurningAnglesAndCheckForTurningBody -- the one call at 0x00752E29; without it VC7.1 expands it (372 v 296 bytes).
inline
#ifdef _MSC_VER
__declspec(noinline)
#endif
bool CTCLook::GetTurningAnglesAndCheckForTurningBody(float& a,float& b)
{
 if(!GetTurningAngles(a,b)) return false;
 float range;
 if(!IsLookTypeBodyOnly() && !(LookFlags&0x80)) range=GetHeadTurnRangeXY();
 else range=DELTA_NOTIONAL_ZERO;
 return !GFIsSignedAngleWithinRange(b,range);
}

void CTCLook::SetBodyMoving()
{
 bool melee=IS_THING_ALIVE(PParentCreature) && PParentCreature->IsInMelee();
 bool dest_reached=true;
 float destination_angle=0.0f;
 float angle_from_north_to_target_xy;
 float rel_angle_difference_xy;
 if(GetTurningAnglesAndCheckForTurningBody(angle_from_north_to_target_xy,rel_angle_difference_xy)) {
  dest_reached=false;
  if(!IsLookTypeBodyOnly() && !(LookFlags&0x80)) {
   destination_angle=angle_from_north_to_target_xy-GetHeadTurnRangeXY()*GFGetSign(rel_angle_difference_xy)*0.25f;
   destination_angle=GET_ROUNDED_ANGLE(destination_angle);
  } else destination_angle=angle_from_north_to_target_xy;
 }
 if(dest_reached) {
  SetBodyTurnState(BodyTurnState|8);
  BodyVelocityXY=0.0f;
  BodyVelocityYZ=0.0f;
 } else {
  GetBodySettingsSlowInFastOut(BodyAngleXY,BodyVelocityXY,BODY_ANGULAR_ACCELERATION_XY,BODY_ANGULAR_VELOCITY_MAX_XY,destination_angle);
  ImplementBodySettings();
 }
}

// CWorld::EAControlledCreatureRoll(const CGameEvent*) -- the roll event: the stick direction rotated by the hero's relative movement angle, as a
//   ControlledStrafeJump combat action against the z-target (or the hero itself)
// Flags: /GS
// Leaf: ?EAControlledCreatureRoll@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062D3D0, 516 bytes, `ret 4`, /GS (security cookie 0x0139C8A8, __security_check_cookie 0x00BFE9F9).
// Identity: ?EAControlledCreatureRoll@CWorld@@QAEXPBVCGameEvent@@@Z (Ego_r.pdb + FableWin.pdb), registered by code pointer (REFERENCED_QUEUE tier 1).
// Callees: CWorld::GetPlayer 0x0049D850, CPlayer::GetPControlledCreature 0x00487DC0, CGameEvent::GetDataPackage 0x009F17A0,
//   CGameEventDataPackage::GetData 0x009F18F0 (five inline GetFloat), CPlayer::GetCurrentMode 0x00633BE0, CVectorMap::LowerBound const 0x004365B0 (PeekTC),
//   CTCTargetingBase::GetPTargetedThing (slot 33), CThingPlayerCreature::GetCurrentRelativeMovementAngleXY 0x006A9640, C3DVector::RotateXY 0x00A14040,
//   C3DVector::AccurateNormalise 0x00A14440, the CCombatAction_ControlledStrafeJump ctor 0x0085C190 (run csj), CThingCreatureBase::SetCurrentAction
//   0x006644F0, ~CCombatActionBase 0x0062E900 (the temporary's implicit dtor). Globals: ?DELTA_NOTIONAL_ZERO@@3MB 0x0129BA3C and the bool 0x013B86E6
//   (NGlobalConsole::EnableHeroRollWhenInProjectileWeaponMode, Ego_d PUB32, one PDB; the byte after NGlobalConsole::EnableHeroJump 0x013B86E5).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE
#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE_TYPED_READERS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCOMBATACTION_CONTROLLEDSTRAFEJUMP_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATACTION_CONTROLLEDSTRAFEJUMP_C3DVECTOR_MEMBERS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatAction_ControlledStrafeJump.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CGameEventDataPackage.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"

extern const float DELTA_NOTIONAL_ZERO;                 // 0x0129BA3C (1e-4f)
namespace NGlobalConsole { extern bool EnableHeroRollWhenInProjectileWeaponMode; }   // 0x013B86E6 (Ego_d)

void CWorld::EAControlledCreatureRoll(const CGameEvent* event)
{
    CPlayer* pplayer = GetPlayer(event->GetPlayerNumber());
    CThingPlayerCreature* phero = pplayer->GetPControlledCreature();
    CGameEventDataPackage event_data;
    event->GetDataPackage(&event_data);
    float x_axis = event_data.GetFloat();
    float y_axis = event_data.GetFloat();
    C3DVector facing;
    facing.X = event_data.GetFloat();
    facing.Y = event_data.GetFloat();
    facing.Z = event_data.GetFloat();
    C3DVector roll_direction(x_axis, y_axis, 0.0f);
    if (IS_THING_ALIVE(phero) && y_axis * y_axis + x_axis * x_axis > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO) {
        if (pplayer->GetCurrentMode() == PLAYER_MODE_USE_PROJECTILE_WEAPON && !NGlobalConsole::EnableHeroRollWhenInProjectileWeaponMode)
            return;
        CThing* target = phero;
        const CTCTargetingBase* targeting;
        if (phero->PeekTC(TCI_TARGETING, &targeting) && pplayer->IsZTargeting()) {
            CThing* ztarget = targeting->GetPTargetedThing();
            if (IS_THING_ALIVE(ztarget))
                target = ztarget;
        }
        float relative_angle = phero->GetCurrentRelativeMovementAngleXY();
        roll_direction.RotateXY(relative_angle);
        roll_direction.AccurateNormalise();
        phero->SetCurrentAction(CCombatAction_ControlledStrafeJump(*phero, *target, roll_direction, facing));
    }
}
from pre2 import CB
from b3 import *
D=CB%('','''#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
%s''')
D=D.replace('#include "engine/NAnimationEvents_CManager.h"\n','#include "engine/CTCPhysicsBase.h"\n#include "engine/NCreatureMode_CModeDragonFlying.h"\n').replace('#define FABLE_RETAIL_CSYMBOLMAP\n#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29\n','').replace('#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED\n','%s')
NAMES='''//   CVectorMap::LowerBound 0x0040F020 (GetTC expanded), operator new 0x00BFEA1A, the constructor of NCreatureMode::CModeDragonFlying 0x008E1150, CCountedPointer<CModeBase>(CModeBase*) 0x00718A00, CTCCreatureModeManager::AddMode 0x0073ACC0'''
wr('008f47e0','''// CCreatureAction_DragonTakeOffIntoFlying::FinishAction() -- switches the physics of the dragon on, removes its component 0x4D, takes it off the hero's list of things that are not solid to him, lifts it by 31.15 units, puts that point in front of
//   MovementPoints and, when the dragon has a creature-mode manager, remembers the first point and adds a CModeDragonFlying; then the base's FinishAction
// Leaf: ?FinishAction@CCreatureAction_DragonTakeOffIntoFlying@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F47E0, 419 bytes.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::RemoveTC 0x004C9840, CPlayerManager::GetMainPlayer 0x00449970, CPlayer::GetPControlledCreature 0x00487DC0, CTCSolidToThing::RemoveThingNotSolidTo 0x00770F20,
//   CThing::GetPos 0x004C73D0, vector<C3DVector>::insert 0x007653B0,
'''+NAMES+''',
//   CCombatActionBase::FinishAction 0x00859A20.
// Classes: the shared headers.
'''+D%('#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION\n','''#define FABLE_RETAIL_CCREATUREACTION_DRAGONTAKEOFFINTOFLYING_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_DRAGONTAKEOFFINTOFLYING_TYPED_MEMBERS
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_CTCSOLIDTOTHING_REMOVETHINGNOTSOLIDTO
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
''')+'''#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCSolidToThing.h"
#include "engine/CCreatureAction_DragonTakeOffIntoFlying.h"
template<> C3DVector* std::vector<C3DVector>::insert(C3DVector*, const C3DVector&);   // 0x007653B0

void CCreatureAction_DragonTakeOffIntoFlying::FinishAction()
{
    PCreature->GetPhysicsTC()->EnablePhysics(true);
    PCreature->RemoveTC(TCI_SOLID_TO_THING);
    CThing* hero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    CTCSolidToThing* solid;
    if (hero->GetTC(&solid))
        solid->RemoveThingNotSolidTo(PCreature.Get());
    const C3DVector& position = PCreature->GetPos();
    C3DVector lifted;
    lifted.X = position.X;
    lifted.Y = position.Y;
    lifted.Z = position.Z + 31.148378f;
    PCreature->GetPhysicsTC()->ResetPosition(lifted);
    MovementPoints.insert(MovementPoints.begin(), lifted);
    CTCCreatureModeManager* modes;
    if (PCreature->GetTC(&modes)) {
        PreviousPoint = MovementPoints[0];
        modes->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeDragonFlying(*PCreature.Get(), MovementPoints, StartPos, 1.0f, PEndAction)));
    }
    CCombatActionBase::FinishAction();
}''')
t=ro('008f4b00')
wr('008f4b00','''// CCreatureAction_DragonFlyInto::Initialise() -- animation FLY_INTO, the base's Initialise, the running time set to the time of one update; when the action has an animation set, both its fractions become the part of the time between delay and end that
//   has already run (0 to 1); when the dragon has a creature-mode manager, a CModeDragonFlying over MovementPoints from PreviousPoint (or the first point) at Speed is added
// Leaf: ?Initialise@CCreatureAction_DragonFlyInto@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F4B00, 422 bytes.
// Callees: CCombatActionBase::SetCombatAnimation 0x008574D0 and Initialise 0x00857520, the virtual GetFrameUpdateTime (slot 62) and GetAnimDelayTime (slot 6), GetPActionAnimSet 0x008F4AA0, CBaseIntelligentPointer::GetPItem 0x00A01B50,
'''+NAMES+'''.
// Classes: the shared headers; CCreatureAction_DragonFlyInto and CAnimSet have none.
'''+D%('#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE\n','')+'''
class CAnimSet { public:
    unsigned char _pad[0x1c];
    float StartFraction;                              // +0x1c
    float CurrentFraction;                            // +0x20
};
namespace { CAnimSet* __fastcall GetPActionAnimSet(CThingCreatureBase& creature, long action); }   // 0x008F4AA0
class CCreatureAction_DragonFlyInto : public CCombatActionBase { public:                           // Ego_r.pdb
    virtual void Initialise();
    C3DVector              Dest;                      // +0x114
    C3DVector              StartPos;                  // +0x120
    C3DVector              PreviousPoint;             // +0x12C
    std::vector<C3DVector> MovementPoints;            // +0x138
    float                  Speed;                     // +0x144
    bool                   UsePreviousPoint;          // +0x148
    CCountedPointer<CCreatureActionBase> PEndAction;  // +0x14C
};

void CCreatureAction_DragonFlyInto::Initialise()
{
    SetCombatAnimation("FLY_INTO");
    CCombatActionBase::Initialise();
    RunningTimeSeconds = GetFrameUpdateTime();
    CAnimSet* set = GetPActionAnimSet(*PCreature.Get(), PAnimEntry->BankIndex);
    float frames_per_second = (float)CMainGameComponent::GetConstantFPS();
    if (set) {
        float delay = GetAnimDelayTime() / frames_per_second;
        float fraction = (RunningTimeSeconds - delay) / (TotalTime / frames_per_second - delay);
        if (fraction < 0.0f)
            fraction = 0.0f;
        else if (fraction > 1.0f)
            fraction = 1.0f;
        set->StartFraction = fraction;
        set->CurrentFraction = fraction;
    }
    CTCCreatureModeManager* modes;
    if (PCreature->GetTC(&modes)) {
        if (!UsePreviousPoint)
            PreviousPoint = MovementPoints[0];
        modes->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeDragonFlying(*PCreature.Get(), MovementPoints, PreviousPoint, Speed, PEndAction)));
    }
}''')
wr('008d5970','''// CCreatureAction_FireMissileTest::PerformAction() -- makes the noise SIMPLE_NOISE and, when a shot definition is given, fires it from the weapon in the primary slot at the target
// Leaf: ?PerformAction@CCreatureAction_FireMissileTest@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D5970, 291 bytes, slot 3.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CCharString's constructor 0x0099EBF0 / destructor 0x0099EAE0, CThingCreatureBase::MakeNoise 0x00662110 and GetShotAccuracyPercentage 0x00663B10, CVectorMap::LowerBound (GetTC
//   expanded, 0x46), CTCCarrying::GetThingInPrimarySlot 0x006A1440, NThingShot::CreateShot(long, ..) 0x007C0AD0, the definition's virtual slot 1 on the last release.
// Classes: the shared headers.
'''+(CB%('#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSHOTACCURACYPERCENTAGE\n','''#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CREATE_SHOT_PASS32
''')).replace('#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE\n#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED\n','').replace('#define FABLE_RETAIL_CSYMBOLMAP\n#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29\n','').replace('#include "engine/CCombatActionBase.h"\n#include "engine/CMainGameComponent.h"\n#include "engine/NAnimationEvents_CManager.h"\n','''#include "engine/CTCCarrying.h"
#include "engine/CMeleeCombatAbilityDef.h"
#include "engine/NThingShotHelpers.h"
#include "engine/CCreatureAction_FireMissileTest.h"
''')+'''
void CCreatureAction_FireMissileTest::PerformAction()
{
    if (PCreature.Get() && !PCreature->IsDead()) {
        PCreature->MakeNoise("SIMPLE_NOISE");
        if (GlobalIndex) {
            long accuracy = PCreature->GetShotAccuracyPercentage();
            CThing* weapon = 0;
            const CThingCreatureBase* creature = PCreature.Get();
            const CTCCarrying* carrying;
            if (creature->PeekTC(TCI_CARRYING, &carrying))
                weapon = carrying->GetThingInPrimarySlot();
            NThingShot::CreateShot(GlobalIndex, PCreature.Get(), weapon, PTarget.Get(), (float)accuracy, 1.0f, 1.0f, CDefPointer<const CMeleeCombatAbilityDef>(), 0, 0);
        }
    }
}''')

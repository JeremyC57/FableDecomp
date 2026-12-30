// CCreatureAction_DragonFlyInto::Initialise() -- animation FLY_INTO, the base's Initialise, the running time set to the time of one update; when the action has an animation set, both its fractions become the part of the time between delay and end that
//   has already run (0 to 1); when the dragon has a creature-mode manager, a CModeDragonFlying over MovementPoints from PreviousPoint (or the first point) at Speed is added
// Leaf: ?Initialise@CCreatureAction_DragonFlyInto@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F4B00, 422 bytes.
// Callees: CCombatActionBase::SetCombatAnimation 0x008574D0 and Initialise 0x00857520, the virtual GetFrameUpdateTime (slot 62) and GetAnimDelayTime (slot 6), GetPActionAnimSet 0x008F4AA0, CBaseIntelligentPointer::GetPItem 0x00A01B50,
//   CVectorMap::LowerBound 0x0040F020 (GetTC expanded), operator new 0x00BFEA1A, the constructor of NCreatureMode::CModeDragonFlying 0x008E1150, CCountedPointer<CModeBase>(CModeBase*) 0x00718A00, CTCCreatureModeManager::AddMode 0x0073ACC0.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANIMINIT_CTORS
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#define FABLE_RETAIL_CCREATUREACTION_DRAGONFLYINTO_VIRTUAL_MODEL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CCombatActionBase.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NCreatureMode_CModeDragonFlying.h"
#include "engine/CAnimSet.h"
#include "engine/CCreatureAction_DragonFlyInto.h"

namespace { CAnimSet* __fastcall GetPActionAnimSet(CThingCreatureBase& creature, long action); }   // 0x008F4AA0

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
        set->SetFrame(CAnimFrameInfo(fraction, fraction));
    }
    CTCCreatureModeManager* modes;
    if (PCreature->GetTC(TCI_ENTITY_MODE_MANAGER, &modes)) {
        if (!UsePreviousPoint)
            PreviousPoint = MovementPoints[0];
        modes->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeDragonFlying(*PCreature.Get(), MovementPoints, PreviousPoint, Speed, PEndAction)));
    }
}

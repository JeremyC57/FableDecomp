// CCreatureAction_DragonTakeOffIntoFlying::FinishAction() -- switches the physics of the dragon on, removes its component 0x4D, takes it off the hero's list of things that are not solid to him, lifts it by 31.15 units, puts that point in front of
//   MovementPoints and, when the dragon has a creature-mode manager, remembers the first point and adds a CModeDragonFlying; then the base's FinishAction
// Leaf: ?FinishAction@CCreatureAction_DragonTakeOffIntoFlying@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F47E0, 419 bytes.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::RemoveTC 0x004C9840, CPlayerManager::GetMainPlayer 0x00449970, CPlayer::GetPControlledCreature 0x00487DC0, CTCSolidToThing::RemoveThingNotSolidTo 0x00770F20,
//   CThing::GetPos 0x004C73D0, vector<C3DVector>::insert 0x007653B0,
//   CVectorMap::LowerBound 0x0040F020 (GetTC expanded), operator new 0x00BFEA1A, the constructor of NCreatureMode::CModeDragonFlying 0x008E1150, CCountedPointer<CModeBase>(CModeBase*) 0x00718A00, CTCCreatureModeManager::AddMode 0x0073ACC0,
//   CCombatActionBase::FinishAction 0x00859A20.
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
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#define FABLE_RETAIL_CCREATUREACTION_DRAGONTAKEOFFINTOFLYING_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_DRAGONTAKEOFFINTOFLYING_TYPED_MEMBERS
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_CTCSOLIDTOTHING_REMOVETHINGNOTSOLIDTO
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CCombatActionBase.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NCreatureMode_CModeDragonFlying.h"
#include "engine/CThingPlayerCreature.h"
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
    if (PCreature->GetTC(TCI_ENTITY_MODE_MANAGER, &modes)) {
        PreviousPoint = MovementPoints[0];
        modes->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeDragonFlying(*PCreature.Get(), MovementPoints, StartPos, 1.0f, PEndAction)));
    }
    CCombatActionBase::FinishAction();
}

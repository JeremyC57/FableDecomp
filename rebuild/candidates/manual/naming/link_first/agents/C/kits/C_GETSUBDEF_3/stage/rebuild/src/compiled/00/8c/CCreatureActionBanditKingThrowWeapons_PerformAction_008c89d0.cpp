// CCreatureAction_BanditKingThrowWeapons::PerformAction() -- a living bandit king takes the things out of the carry slots of his right and left hand and throws each living one at the target as a shot that knocks down; the next weapon of the right-hand weapon's definition is kept by the boss component
// Leaf: ?PerformAction@CCreatureAction_BanditKingThrowWeapons@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C89D0, 595 bytes (+ int3 padding), virtual, plain `ret`.
// Text: FableWin.pdb has it in combat_action_bandit_king.cpp, lines 446-511; the order of the calls is that of FableWin.exe 0x02A0A0F0. Its two debug
//   messages (no carrying component, not a weapon) are not in Fable.exe.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CVectorMap::LowerBound 0x0040F020 (GetTC in line: TCI_CARRYING, TCI_BOSS, TCI_SHOT_DEFINITION),
//   CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CCreatureActionBase::PeekDefinitionManager 0x00692910,
//   CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410, CTCCarrying::RemoveThingInCarrySlot 0x006A16A0,
//   CDefClassBase::GetSubDef<CWeaponDef> 0x0042B1A6, CThingCreatureBase::GetShotAccuracyPercentage 0x00663B10, NThingShot::CreateShot(CThing&, ..)
//   0x007C0E80, slot 43 of the physics component (SetInteractionFlags), NThingShot::CTCShotDefinitionBase::SetKnockDown 0x007BED30.
// SetInteractionFlags: 2 is PHYSICS_COLLIDE_LANDSCAPE of EPhysicsInteractionType in the three PDBs; written as a number, because no shared header has the enum yet.
// Shape: the body of GetSubDef<CWeaponDef> has to be in sight: VC7.1 then knows that the address of the handle is not kept.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CWEAPONDEF_SIZE_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_HASBASEDEF
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSHOTACCURACYPERCENTAGE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGTHROWWEAPONS
#define FABLE_RETAIL_CTCCARRYING_SLOTACCESS
#define FABLE_RETAIL_CTCBOSS_SETNEXTWEAPON
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SETKNOCKDOWN
#define FABLE_RETAIL_CREATE_SHOT_PASS32
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CWeaponDef.h"
#include "engine/CThingBaseDef.h"
#include "engine/CMeleeCombatAbilityDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCBoss.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/NThingShotHelpers.h"
#include "engine/CCreatureAction_BanditKingThrowWeapons.h"

void CCreatureAction_BanditKingThrowWeapons::PerformAction()
{
    if (!IS_THING_ALIVE(PCreature))
        return;
    CTCCarrying* carrying;
    PCreature->GetTC(&carrying);
    long slots[2];
    {
        CCharString name("CARRY_SLOT_RIGHT_HAND");
        slots[0] = PeekDefinitionManager().GetDefGlobalIndexFromName(name);
    }
    {
        CCharString name("CARRY_SLOT_LEFT_HAND");
        slots[1] = PeekDefinitionManager().GetDefGlobalIndexFromName(name);
    }
    for (long i = 0; i < 2; ++i) {
        CThing* weapon = carrying->RemoveThingInCarrySlot(slots[i], false);
        if (IS_THING_ALIVE(weapon)) {
            if (i == 0) {
                CDefPointer<const CWeaponDef> def;
                if (weapon->HasBaseDef() && weapon->PeekBaseDef().GetSubDef(&def)) {
                    CTCBoss* boss;
                    if (PCreature->GetTC(&boss))
                        boss->SetNextWeapon(def->NextWeaponForBoss);
                }
            }
            CThing* shot;
            {
                CDefPointer<const CMeleeCombatAbilityDef> ability;
                shot = NThingShot::CreateShot(*weapon, PCreature.Get(), weapon, Target.Get(), (float)PCreature->GetShotAccuracyPercentage(), 1.0f, 1.0f, ability, -1);
            }
            if (shot) {
                shot->GetPhysicsTC()->SetInteractionFlags(2);
                NThingShot::CTCShotDefinitionBase* shot_definition;
                if (shot->GetTC(TCI_SHOT_DEFINITION, &shot_definition))
                    shot_definition->SetKnockDown(true);
            }
        }
    }
}

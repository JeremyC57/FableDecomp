// CCreatureAction_DragonFlight::PerformAction() -- with a target: fires the shot of the creature's weapon definition at it, with the creature's shot accuracy
// Leaf: ?PerformAction@CCreatureAction_DragonFlight@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F3020, 212 bytes (+ int3 padding), virtual (slot 3), plain `ret`.
// Text: the order of the calls is that of FableWin.exe 0x02AF5BE0. That build first calls CCombatActionBase::PerformAction; Fable.exe has no such call here.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CDefClassBase::GetSubDef<CWeaponDef> 0x0042B1A6, CThingCreatureBase::GetShotAccuracyPercentage
//   0x00663B10, NThingShot::CreateShot(long, ..) 0x007C0AD0, the definitions' virtual slot 1 on the last release.
// Shape: the body of GetSubDef<CWeaponDef> has to be in sight: VC7.1 then knows that the address of the handle is not kept.
#include "fable_compiler.h"
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CWEAPONDEF_SIZE_BODY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSHOTACCURACYPERCENTAGE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCREATUREACTION_DRAGONFLIGHT_VIRTUAL_MODEL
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
#include "engine/NThingShotHelpers.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonFlight.h"

void CCreatureAction_DragonFlight::PerformAction()
{
    if (PTarget.Get()) {
        CDefPointer<const CWeaponDef> weapon_def;
        if (PCreature->PeekBaseDef().GetSubDef(&weapon_def)) {
            long shot = weapon_def->Shot;
            long accuracy = PCreature->GetShotAccuracyPercentage();
            CDefPointer<const CMeleeCombatAbilityDef> ability;
            NThingShot::CreateShot(shot, PCreature.Get(), 0, PTarget.Get(), (float)accuracy, 1.0f, 1.0f, ability, 0, 0);
        }
    }
}

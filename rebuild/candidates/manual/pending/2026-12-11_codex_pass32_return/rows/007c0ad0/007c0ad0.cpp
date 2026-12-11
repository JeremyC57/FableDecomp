// Leaf: ?CreateShot@NThingShot@@YIPAVCThing@@JPAV2@0PBV2@MMMABV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@PBVC3DVector@@PBVCRightHandedSet@@@Z
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_OWNER_BODY
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGSHOTDEF_DEFSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_CTHING_BULLETTIMEOVERRIDE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_GETNUMBER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_CLASSTYPENAME
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CPlayer.h"
#include "engine/CThingObject.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingAICreatureInit.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CThingShotDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"

#include "engine/ThingAlive.h"
#include "engine/GFDebugPDynamicCast.h"
#include "fable_assert.h"
#define FABLE_RETAIL_CREATE_SHOT_PASS32
#include "engine/NThingShotHelpers.h"
#include "engine/NGlobalConsole.h"

namespace NThingShot {
CThing* __fastcall CreateShot(long def_index, CThing* pshooter, CThing* pweapon, const CThing* ptarget, float accuracy_percentage,
                              float shot_damage_multiplier, float shot_buildup_time, const CDefPointer<const CMeleeCombatAbilityDef>& pability_def,
                              const C3DVector* pos, const CRightHandedSet* rhs)
{
    if (!NGlobalConsole::GEnableShots)
        return 0;
    FABLE_RETAIL_ASSERT(pshooter != 0);
    FABLE_RETAIL_ASSERT(def_index != 0);

    C3DVector pos_to_use;
    CRightHandedSet rhs_to_use;
    if (!pos || !rhs) {
        GetCreatureFirePosAndOrientation(*pshooter, pos_to_use, rhs_to_use);
    } else {
        pos_to_use = *pos;
        rhs_to_use = *rhs;
    }
    CDefPointer<const CThingShotDef> pshot_def;
    const CGameDefinitionManager& defn_man = CMainGameComponent::Get()->PeekDefinitionManager();
    defn_man.GetDef(def_index, &pshot_def);
    long obj_def_index = pshot_def->ObjectDef;
    FABLE_RETAIL_ASSERT(obj_def_index >= 0);
    const CCharString& class_type_name = defn_man.GetDefClassTypeNameFromGlobalIndex(obj_def_index);
    CThingGameObject* pobject = 0;
    if (class_type_name == "OBJECT") {
        pobject = CThingObject::Create(obj_def_index, pos_to_use, pshooter->GetPlayer().GetNumber(), &rhs_to_use, 0, "");
    } else if (class_type_name == "CREATURE") {
        pobject = CThingAICreature::Create(obj_def_index, pos_to_use, pshooter->GetPlayer().GetNumber(),
                                         CThingAICreatureInit());
        CTCCreatureModeManager* ptc_cmm;
        pobject->GetTC(&ptc_cmm);
        ptc_cmm->AddMode(57);
        pobject->GetPhysicsTC()->SetRHSet(rhs_to_use);
        CCharString script_name_base("creature_shot");
        CCharString script_name;
        if (IS_THING_ALIVE(pshooter))
            script_name = pshooter->GetScriptName() + "_" + script_name_base;
        else
            script_name = script_name_base;
        pobject->SetScriptName(script_name);
    }
    FABLE_RETAIL_ASSERT(IS_THING_ALIVE(pobject));
    CTCShotDefinitionBase* ptc_shot = GFDebugPDynamicCast(
        pobject->AddTC(pshot_def->ShotDefinitionClassName, true, 0), static_cast<CTCShotDefinitionBase*>(0));
    FABLE_RETAIL_ASSERT(ptc_shot != 0);
    ptc_shot->Init(pshot_def, pshooter, pweapon, ptarget, accuracy_percentage, shot_damage_multiplier, shot_buildup_time, pability_def);
    return pobject;
}
}

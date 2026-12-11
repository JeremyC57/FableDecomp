// Leaf: ?CreateShot@NThingShot@@YIPAVCThing@@AAV2@PAV2@1PBV2@MMMABV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@J@Z
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHINGSHOTDEF_DEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT
#define FABLE_RETAIL_CREATE_SHOT_PASS32
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_GETCREATEDSHOTDEFGLOBALINDEX
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingShotDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/NThingShotHelpers.h"
#include "engine/NGlobalConsole.h"
#include "engine/CTCWeapon.h"

namespace NThingShot {
CThing* __fastcall CreateShot(CThing& shot, CThing* pshooter, CThing* pweapon, const CThing* ptarget,
                             float accuracy_percentage, float shot_damage_multiplier, float shot_buildup_time,
                             const CDefPointer<const CMeleeCombatAbilityDef>& pability_def, long shot_type_override)
{
    if (!NGlobalConsole::GEnableShots)
        return 0;
    if (pweapon == 0) {
        pweapon = pshooter;
        if (pweapon == 0)
            return 0;
    }
    const CTCWeapon* ptc_weapon;
    pweapon->PeekTC(&ptc_weapon);
    long def_index = shot_type_override > 0 ? shot_type_override : ptc_weapon->GetCreatedShotDefGlobalIndex();
    if (def_index >= 0) {
        CDefPointer<const CThingShotDef> pshot_def(NULL_DEF);
        CMainGameComponent::Get()->PeekDefinitionManager().GetDef<CThingShotDef>(def_index, &pshot_def);
        CTCShotDefinitionBase* ptc_shot =
            GFDebugPDynamicCast(shot.AddTC(pshot_def->ShotDefinitionClassName, true, 0), static_cast<CTCShotDefinitionBase*>(0));
        ptc_shot->Init(pshot_def, pshooter, pweapon, ptarget, accuracy_percentage, shot_damage_multiplier, shot_buildup_time, pability_def);
        return &shot;
    }
    return 0;
}
}   // namespace NThingShot

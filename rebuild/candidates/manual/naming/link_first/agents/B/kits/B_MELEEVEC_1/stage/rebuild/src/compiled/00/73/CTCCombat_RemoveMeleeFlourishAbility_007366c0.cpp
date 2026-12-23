// CTCCombat::RemoveMeleeFlourishAbility(long def_index) -- remove the melee combat ability with this def index from AbilityList and refresh the usable abilities
// Leaf: ?RemoveMeleeFlourishAbility@CTCCombat@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007366C0, 149 bytes, `ret 4`. Name: Ego_r.pdb. Layout: AbilityList = vector<CDefPointer<const CMeleeCombatAbilityDef> > at +0x2C.
// Callees: GetDefinitionManager 0x006869D0, CDefinitionManager::GetDef<CMeleeCombatAbilityDef>(long) 0x00737F80, std::__find 0x00738810, std::remove_copy 0x00738720,
//   std::__copy 0x00737CF0, std::__destroy_aux 0x00738C20, UpdateUsableMeleeCombatAbilities 0x00736590.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCCOMBAT_ABILITYLIST
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITY_MEMBERS
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CTHINGCREATUREBASE_COMBATTYPE
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEROCOMBATDEF
#define FABLE_RETAIL_CCOMBATTYPEDEF
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CDEFPOINTER_EQUAL
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "engine/ECombatAbilityDataType.h"
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThingCreatureBase.h"
#include "stlport/fable_algorithm.h"
#include "stlport/targeting_algorithms.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CMeleeCombatAbilityDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCCombat.h"

void CTCCombat::RemoveMeleeFlourishAbility(long def_index)
{
    CDefPointer<const CMeleeCombatAbilityDef> def;
    GetDefinitionManager().GetDef(def_index, &def);
    AbilityList.erase(std::remove(AbilityList.begin(), AbilityList.end(), def), AbilityList.end());
    UpdateUsableMeleeCombatAbilities();
}

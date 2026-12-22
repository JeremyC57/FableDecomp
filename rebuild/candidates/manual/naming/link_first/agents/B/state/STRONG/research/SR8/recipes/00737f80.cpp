// Leaf: ??$GetDef@VCMeleeCombatAbilityDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"

class CMeleeCombatAbilityDef;

template bool CDefinitionManager::GetDef<CMeleeCombatAbilityDef>(long, CDefPointer<const CMeleeCombatAbilityDef>*) const;

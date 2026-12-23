// Leaf: ??$GetDef@VCCombatSequenceDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCCombatSequenceDef@@@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
class CCombatSequenceDef;

template bool CDefinitionManager::GetDef<CCombatSequenceDef>(long, CDefPointer<const CCombatSequenceDef>*) const;

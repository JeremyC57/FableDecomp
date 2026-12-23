// CDefinitionManager::GetDef<CMeleeCombatAbilityDef>(long, CDefPointer&) -- fetch the def by its global index into *out; false when there is none
// Leaf: ??$GetDef@VCMeleeCombatAbilityDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00737F80, 108 bytes, thiscall. Callee: GetPDefFromGlobalIndex 0x009AD9E0 (const). Callers: 0x007366C0, 0x00736640, 0x007363A0.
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

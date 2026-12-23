// CDefinitionManager::GetDef<CMeleeCombatAbilityDef>(const CCharString&, CDefPointer&) -- fetch the def by its instantiation name into *out; false when there is none
// Leaf: ??$GetDef@VCMeleeCombatAbilityDef@@@CDefinitionManager@@QBE_NABVCCharString@@PAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00737FF0, 104 bytes, thiscall. Callee: GetPDefFromInstantiationName 0x009ADA40. Caller: CTCCombat::OnCreate 0x007363A0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"

class CMeleeCombatAbilityDef;

template bool CDefinitionManager::GetDef<CMeleeCombatAbilityDef>(const CCharString&, CDefPointer<const CMeleeCombatAbilityDef>*) const;

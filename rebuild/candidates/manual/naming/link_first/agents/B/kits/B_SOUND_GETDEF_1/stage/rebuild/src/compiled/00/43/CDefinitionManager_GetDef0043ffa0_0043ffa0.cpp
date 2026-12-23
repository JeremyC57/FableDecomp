// CDefinitionManager::GetDef<CCreatureAbilityDef>(long index, CDefPointer<const CCreatureAbilityDef>* out) const -- fetch the def with this global index into out; false for no index or no def
// Leaf: ??$GetDef@VCCreatureAbilityDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCCreatureAbilityDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0043FFA0, length 108 bytes. Name: FableWin.pdb. Callee: GetPDefFromGlobalIndex 0x009AD9E0.
// The body is the shared header's, instantiated here; the callers hold equal pick-any copies.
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

class CCreatureAbilityDef;

template bool CDefinitionManager::GetDef<CCreatureAbilityDef>(long, CDefPointer<const CCreatureAbilityDef>*) const;

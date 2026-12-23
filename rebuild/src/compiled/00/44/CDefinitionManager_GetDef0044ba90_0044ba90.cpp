// CDefinitionManager::GetDef<CPlayerDef>(long index, CDefPointer<const CPlayerDef>* out) const -- fetch the def with this global index into out; false for no index or no def
// Leaf: ??$GetDef@VCPlayerDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCPlayerDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0044BA90, length 108 bytes. Name: FableWin.pdb. Callee: GetPDefFromGlobalIndex 0x009AD9E0.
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

class CPlayerDef;

template bool CDefinitionManager::GetDef<CPlayerDef>(long, CDefPointer<const CPlayerDef>*) const;

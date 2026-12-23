// CDefinitionManager::GetDef<CThingShotDef>(long index, CDefPointer<const CThingShotDef>* out) const -- fetch the def with this global index into out; false for no index or no def
// Leaf: ??$GetDef@VCThingShotDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCThingShotDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0078B230, length 108 bytes. Name: FableWin.pdb. Callee: GetPDefFromGlobalIndex 0x009AD9E0.
// The body is the shared header's, instantiated here; the callers hold equal pick-any copies.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"

class CThingShotDef;

template bool CDefinitionManager::GetDef<CThingShotDef>(long, CDefPointer<const CThingShotDef>*) const;

// Leaf: ??$GetDef@VCControlsDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCControlsDef@@@@@Z
// Flags: /Gr
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CControlsDef.h"
#include "engine/CGameDefinitionManager.h"
template bool CDefinitionManager::GetDef<CControlsDef>(long,CDefPointer<const CControlsDef>*)const;

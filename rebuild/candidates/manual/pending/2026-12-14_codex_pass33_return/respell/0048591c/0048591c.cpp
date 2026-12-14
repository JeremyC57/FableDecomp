// Leaf: ??$GetDef@VCInventoryDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCInventoryDef@@@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_INLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#include "engine/CInventoryDef.h"
#include "engine/CDefinitionManager.h"

template bool CDefinitionManager::GetDef(long, CDefPointer<const CInventoryDef>*) const;

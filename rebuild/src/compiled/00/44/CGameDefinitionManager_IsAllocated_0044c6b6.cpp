// Leaf: ?IsAllocated@CGameDefinitionManager@@SI_NXZ
// Flags: /Os
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_SET_OWNER_PASS30
#include "fable_string.h"
#include "engine/CGameDefinitionManager.h"

bool FABLE_FASTCALL CGameDefinitionManager::IsAllocated()
{
    return !PClass.IsNull();
}

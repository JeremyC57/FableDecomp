// Leaf: ?Get@CGameDefinitionManager@@SIAAV1@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_SET_OWNER_PASS30
#include "fable_string.h"
#include "engine/CGameDefinitionManager.h"

#ifndef FABLE_TEST_GAME_DEFINITION_MANAGER_DECLARATIONS
CGameDefinitionManager& FABLE_FASTCALL CGameDefinitionManager::Get()
{
    return *PClass;
}
#endif

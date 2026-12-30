// Leaf: ??$GetDef@VCOpinionSourceDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCOpinionSourceDef@@@@@Z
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

class COpinionSourceDef;

template bool CDefinitionManager::GetDef<COpinionSourceDef>(long, CDefPointer<const COpinionSourceDef>*) const;

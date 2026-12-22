// Leaf: ?GetNumberOfKeysToUnlock@CTCChest@@QBEJAAVCCharString@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHESTDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCHESTDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCCHEST_MEMBERS
#define FABLE_RETAIL_CTCBASE_GAMEQUERIES
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CChestDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCChest.h"
#include "engine/CDefString.h"
#include "engine/CGameDefinitionManager.h"

long CTCChest::GetNumberOfKeysToUnlock(CCharString& key_name) const
{
    CDefPointer<const CChestDef> def;
    if (ParentThing->PeekBaseDef().GetSubDef(&def) && def->OpenerObject > 0 && def->OpenersRequired > 0) {
        key_name = GetDefinitionManager().GetDefNameFromGlobalIndex(def->OpenerObject);
        return def->OpenersRequired;
    }
    key_name = "";
    return 0;
}

// Leaf: ?OnCreate@CThingAICreature@@MAE_NXZ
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
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_SUSPENDERS
#define FABLE_RETAIL_CTHINGAICREATURE_INITFROMDEF
#define FABLE_RETAIL_CTHINGCREATUREDEF_MEMBERS
#define FABLE_RETAIL_CDEFSTRING_EQUALS
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_CBRAINDEF_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGAICREATURE_ONCREATE
#define FABLE_RETAIL_CTHINGCREATUREBASE_CREATEDEFAULTWEAPONS
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONCREATE
#define FABLE_RETAIL_CTHINGPHYSICAL_VALIDATEINITIALISATION
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThingCreatureBase.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CBrainDef.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefString.h"
#include "engine/CThingAICreature.h"

bool CThingAICreature::OnCreate()
{
    if (CThingCreatureBase::OnCreate()) {
        InitialiseFromDef();
        IsShowingDebugInfo = false;
        if (ValidateInitialisation()) {
            CreateDefaultWeapons();
            if (PDef->BrainDef > 0) {
                CDefPointer<const CBrainDef> brain_def;
                PeekDefinitionManager().GetDef(PeekDefinition().BrainDef, &brain_def);
                if (brain_def->GetInstantiationName() == "BRAIN_NULL")
                    SuspendAI(true, 0);
            } else
                SuspendAI(true, 0);
            return true;
        }
    }
    return false;
}

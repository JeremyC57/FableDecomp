// Leaf: ?OnInitialActivate@CTCTargetingSpirit@@UAEXXZ
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE   // nfb21 (DEF64): the STLport const member-template find (0x007F9830 self, longfind1)
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CTARGETINGDEF_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTargetingDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCTargetingSpirit.h"

void CTCTargetingSpirit::OnInitialActivate()
{
    CTCTargetingBase::OnInitialActivate();
    CDefPointer<const CTargetingDef> def;
    ParentThing->PeekBaseDef().GetSubDef(&def);
    MaxTargetingDistance = def->GetTargetingRange((ETargetingType)0x10);
}

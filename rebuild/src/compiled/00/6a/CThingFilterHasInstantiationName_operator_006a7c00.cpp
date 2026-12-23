// Leaf: ??RCThingFilter_HasInstantiationName@@QBE_NABVCThing@@@Z
// Flags: /O2 /Oy /W3 /Oa
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_EQ_CHARSTRING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBATTLECHARGE_CREATEHIT_PASS27
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefString.h"
#include "engine/CThingFilter_HasInstantiationName.h"

bool CThingFilter_HasInstantiationName::operator()(const CThing& thing) const
{
    return thing.PeekBaseDef().GetInstantiationName() == InstantiationName;
}

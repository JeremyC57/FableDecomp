// /Zs header probe for 0x0083C230: CThingSwitch::SerialiseGameState(CPersistContext&) on engine/CThingSwitch.h (opt-ins as 0x0083C1E0)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSwitch.h"
bool CThingSwitch::SerialiseGameState(CPersistContext& context)
{
    return CThingPhysical::SerialiseGameState(context);
}

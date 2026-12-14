// Leaf: ??RCThingFilter_IsInQuestOrNullQuest@@QBE_NABVCThing@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETSERIALISATIONSECTIONNAME
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingFilter_IsInQuestOrNullQuest.h"
bool CThingFilter_IsInQuestOrNullQuest::operator()(const CThing& thing) const
{
    return thing.GetSerialisationSectionName()==QuestSectionName || thing.GetSerialisationSectionName()=="NULL" || thing.GetSerialisationSectionName()=="";
}

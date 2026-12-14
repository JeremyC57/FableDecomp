// Leaf: ?SetPVillage@CTCVillageMember@@QAEXPAVCTCVillage@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_LEVELPERSISTENCE
#include "engine/CTCVillage.h"
#include "engine/CThing.h"
#include "engine/CTCVillageMember.h"

void CTCVillageMember::SetPVillage(CTCVillage* village)
{
    PVillage = 0;
    if (village)
        PVillage = &village->GetParentThing();
    if (GetParentThing().GetType() == 1) {
        GetParentThing().SetAsGameStatePersisted(village ? true : false);
        GetParentThing().SetAsLevelPersistent(village ? true : false);
    }
}

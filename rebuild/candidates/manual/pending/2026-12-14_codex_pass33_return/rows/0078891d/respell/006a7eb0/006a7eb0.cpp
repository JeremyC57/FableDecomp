// Leaf: ??RCThingFilter_IsNotList@@QBE_NABVCThing@@@Z
// Flags: /O2 /Oy
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingFilter_IsNotList.h"

bool CThingFilter_IsNotList::operator()(const CThing& thing) const
{
    if (PNotList) {
        int count = PNotList->size();
        for (int i = 0; i < count; ++i) {
            if ((*PNotList)[i] == &thing) return false;
        }
        return true;
    }
    int count = PNotList2->size();
    for (int i = 0; i < count; ++i) {
        if ((*PNotList2)[i].Get() == &thing) return false;
    }
    return true;
}

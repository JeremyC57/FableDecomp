// Leaf: ?RemoveElementsForThing@CDrawQuestInfo@NPlayerGui@@QAEXABVCThing@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_QUEST_REMOVE_THING_PASS33
#include "engine/CThingPhysical.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"

#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace NPlayerGui {
void CDrawQuestInfo::RemoveElementsForThing(const CThing& thing)
{
    typedef std::list<CCountedPointer<CQuestInfoElement> > ElementList;
    for (ElementList::iterator it=Elements.begin(); it!=Elements.end(); ++it) {
        CQuestInfoElement* element = (*it).Get();
        if (element->GetType() == QUEST_INFO_ELEMENT_BAR) {
            CQuestInfoElementBar* bar = static_cast<CQuestInfoElementBar*>(element);
            if (bar->ThingValid && bar->PThing.Get() == &thing) {
                RemoveElement(element->ID);
                return;
            }
        }
    }
}
}

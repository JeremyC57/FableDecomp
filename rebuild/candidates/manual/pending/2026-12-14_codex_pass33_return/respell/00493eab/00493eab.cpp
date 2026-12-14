// Leaf: ??$FindAllMessages@VCMessageEventFilter_IsOfType@@@CMessageEventManager@@QBE?BJABVCMessageEventFilter_IsOfType@@AAV?$list@PBVCMessageEvent@@V?$allocator@PBVCMessageEvent@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CMessageEventManager.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"

#pragma optimize("s", on)
namespace std {
typedef const CMessageEvent* EventPtr;
template<> inline size_t list<EventPtr>::size() const
{
    return distance(begin(), end());
}
template<> void list<EventPtr>::push_back(const EventPtr& value);
}

#pragma optimize("y", off)
template<> inline const long CMessageEventManager::FindAllMessages<CMessageEventFilter_IsOfType>(
    const CMessageEventFilter_IsOfType& filter, std::list<const CMessageEvent*>& found) const
{
    for (std::list<CMessageEvent>::const_iterator it = Messages.begin(); it != Messages.end(); ++it) {
        const CMessageEvent& event = *it;
        if (filter(event))
            found.push_back(&event);
    }
    return found.size();
}

// Fidelity: scaffolding, not retail. Retain this specialization's own address.
namespace {
typedef const long (CMessageEventManager::*Find)(const CMessageEventFilter_IsOfType&,std::list<const CMessageEvent*>&) const;
Find FindAddress() { return &CMessageEventManager::FindAllMessages<CMessageEventFilter_IsOfType>; }
}

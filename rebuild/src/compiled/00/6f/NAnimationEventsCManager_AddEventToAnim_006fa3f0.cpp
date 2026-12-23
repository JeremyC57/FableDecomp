// NAnimationEvents::CManager::AddEventToAnim(ulong,const CEvent&) -- append extra event to existing animation, or insert a new sorted animation/event entry; mark saved state dirty.
// Native006FA3F0 length236. Native vector-map16 at+2C; donor20 at+34; CSmallVector8/Event8/Pair12 from PDB.
// Leaf: ?AddEventToAnim@CManager@NAnimationEvents@@QAEXKABVCEvent@2@@Z
// Model (2026-12-23): the shared headers in place of the local CManager, CSmallVector and CVectorMap; vector::push_back 0x006FCD90 is called.
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_PUSH_BACK
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CManager.h"

typedef CSmallVector<NAnimationEvents::CEvent, 32> EventVector;
extern template void std::vector<std::pair<unsigned long, EventVector> >::push_back(const std::pair<unsigned long, EventVector>&);

void NAnimationEvents::CManager::AddEventToAnim(unsigned long animation, const CEvent& event)
{
    CVectorMap<unsigned long, EventVector>::iterator entry = AnimToExtraEventsMap.Find(animation);
    if (entry == AnimToExtraEventsMap.end()) {
        AnimToExtraEventsMap.Insert(animation, EventVector(1, event));
        AnimToExtraEventsMap.Update();
    }
    else
        entry->second.push_back(event);
    DifferentToSavedCopy = true;
}

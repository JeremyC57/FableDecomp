// NAnimationEvents::CManager::AnimHasEvent(unsigned long animation, const CCharString& event) const -- true when the animation's own event table has the event (0x006F9640) or, when embedded events are enabled (+0x3d), when the animation's stats carry it (AnimHasEmbeddedEvent @ 0x006F90D0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F9720, length 46 bytes.
// Leaf: ?AnimHasEvent@CManager@NAnimationEvents@@QBE_NKABVCCharString@@@Z
// Callees: 0x006F9640 AnimHasExtraEvent (the event-table test), AnimHasEmbeddedEvent @ 0x006F90D0. Shape: the arguments in ebx/edi pushed twice, the flag byte tested with `mov cl ; test cl,cl`, the result of either call left in al, `ret 8`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
#define FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_ANIMHASEVENT_PARTS
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/NAnimationEvents_CManager.h"
bool NAnimationEvents::CManager::AnimHasEvent(unsigned long animation, const CCharString& event) const
{
    bool found = AnimHasExtraEvent(animation, event);
    if (!found && UseEmbeddedEvents)
        found = AnimHasEmbeddedEvent(animation, event);
    return found;
}

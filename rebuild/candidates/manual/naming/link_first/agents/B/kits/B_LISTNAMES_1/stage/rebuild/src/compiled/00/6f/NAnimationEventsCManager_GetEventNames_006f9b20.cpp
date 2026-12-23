// NAnimationEvents::CManager::GetEventNames(unsigned long anim, vector<CCharString>& names) const -- the embedded event names, if they are in use, then the extra ones
// Leaf: ?GetEventNames@CManager@NAnimationEvents@@QBEXKAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F9B20, 40 bytes, `ret 8`.
// Callees: GetEmbeddedEventNames 0x006F9240, GetExtraEventNames 0x006F9AC0. The twin GetEvents 0x006F9BB0 has the same form.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29              // GetEventNames
#define FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_EVENT_NAMES
#define FABLE_RETAIL_CSMALLVECTOR_CONST_ACCESS
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CManager.h"

void NAnimationEvents::CManager::GetEventNames(unsigned long anim, std::vector<CCharString>& names) const
{
    if (UseEmbeddedEvents)
        GetEmbeddedEventNames(anim, names);
    GetExtraEventNames(anim, names);
}

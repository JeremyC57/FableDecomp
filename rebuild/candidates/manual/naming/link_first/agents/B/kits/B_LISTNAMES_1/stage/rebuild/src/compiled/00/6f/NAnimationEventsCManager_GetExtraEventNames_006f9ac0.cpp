// NAnimationEvents::CManager::GetExtraEventNames(unsigned long anim, vector<CCharString>& names) const -- append the name of every extra event of `anim`
// Leaf: ?GetExtraEventNames@CManager@NAnimationEvents@@ABEXKAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F9AC0, 90 bytes, `ret 8`.
// Callees: CVectorMap<unsigned long, CSmallVector<CEvent,32> >::LowerBound 0x006FAF80, std::for_each<const CEvent*, CFillEventNames> 0x006FC8E0.
// Name: Ego_r.pdb and FableWin.pdb (private; the row had it public). The twin GetExtraEvents 0x006F9B50 has the same form.
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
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
namespace NAnimationEvents {
class CFillEventNames {                                   // Ego_r.pdb: 8 bytes
public:
    std::vector<CCharString>* EventNames;                 // +0x00
    const CSymbolMap* EventSymbolMap;                     // +0x04
    CFillEventNames(std::vector<CCharString>& names, const CSymbolMap& symbols) : EventNames(&names), EventSymbolMap(&symbols) {}
    void operator()(const CEvent& event);                 // inlined into for_each 0x006FC8E0
};
}
namespace std {
template<class Iterator, class Function> Function FABLE_FASTCALL for_each(Iterator, Iterator, Function);
}

void NAnimationEvents::CManager::GetExtraEventNames(unsigned long anim, std::vector<CCharString>& names) const
{
    const CSmallVector<CEvent, 32>* events = GetPExtraAnimEvents(anim);
    if (events)
        std::for_each(events->begin(), events->end(), CFillEventNames(names, EventSymbolMap));
}

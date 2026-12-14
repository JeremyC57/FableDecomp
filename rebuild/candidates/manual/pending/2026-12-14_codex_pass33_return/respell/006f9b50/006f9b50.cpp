// Leaf: ?GetExtraEvents@CManager@NAnimationEvents@@ABEXKAAV?$vector@U?$pair@VCCharString@@M@std@@V?$allocator@U?$pair@VCCharString@@M@std@@@2@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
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
class CFillEvents {
public:
    std::vector<std::pair<CCharString,float> >* Events;
    const CSymbolMap* EventSymbolMap;
    CFillEvents(std::vector<std::pair<CCharString,float> >& events,const CSymbolMap& symbols)
        : Events(&events), EventSymbolMap(&symbols) {}
    void operator()(const CEvent& event);
};
}
namespace std {
template<class Iterator, class Function> Function FABLE_FASTCALL for_each(Iterator, Iterator, Function);
}

void NAnimationEvents::CManager::GetExtraEvents(unsigned long anim, std::vector<std::pair<CCharString,float> >& events) const
{
    const CSmallVector<CEvent,32>* extra = GetPExtraAnimEvents(anim);
    if (extra)
        std::for_each(extra->begin(),extra->end(),CFillEvents(events,EventSymbolMap));
}

// Leaf: ?GetEvents@CManager@NAnimationEvents@@UBEXKAAV?$vector@U?$pair@VCCharString@@M@std@@V?$allocator@U?$pair@VCCharString@@M@std@@@2@@std@@@Z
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

void NAnimationEvents::CManager::GetEvents(unsigned long anim, std::vector<std::pair<CCharString,float> >& events) const
{
    if (UseEmbeddedEvents)
        GetEmbeddedEvents(anim,events);
    GetExtraEvents(anim,events);
}

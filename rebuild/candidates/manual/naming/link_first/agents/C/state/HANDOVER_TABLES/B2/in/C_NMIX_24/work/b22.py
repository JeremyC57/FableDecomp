from b3 import *
from b21 import B0
wr('006f9640','''// NAnimationEvents::CManager::AnimHasExtraEvent(unsigned long animation, const CCharString& event) const -- true when the manager's own table has the event for the animation
// Leaf: ?AnimHasExtraEvent@CManager@NAnimationEvents@@ABE_NKABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F9640, 126 bytes, `ret 8`.
// Name: private in Ego_r.pdb and FableWin.pdb.
// Callees: CVectorMap::LowerBound 0x006FAF80, CSymbolMap::FindSymbol(const CCharString&, long&) const 0x009E5170, std::__find_if 0x006F8EA0.
// Classes: the shared headers; CIsEventIndexEqualTo (Ego_r.pdb) has none.
'''+B0+'''#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL
#define FABLE_RETAIL_CSMALLVECTOR_CONST_ACCESS
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
#define FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_ANIMHASEVENT_PARTS
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/NAnimationEvents_CManager.h"
namespace NAnimationEvents {
class CIsEventIndexEqualTo { public:
    CIsEventIndexEqualTo(unsigned long index) : Index(index) { }
    bool operator()(const CEvent& event) const { return event.Index == Index; }
    unsigned long Index;
};
}

bool NAnimationEvents::CManager::AnimHasExtraEvent(unsigned long animation, const CCharString& event) const
{
    bool result = false;
    const CSmallVector<CEvent, 32>* events = GetPExtraAnimEvents(animation);
    if (events) {
        long index = -1;
        if (EventSymbolMap.FindSymbol(event, index)) {
            if (std::find_if(events->begin(), events->end(), CIsEventIndexEqualTo(index)) != events->end())
                result = true;
        }
    }
    return result;
}''')

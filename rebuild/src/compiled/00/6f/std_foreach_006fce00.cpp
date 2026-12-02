// std::for_each<const NAnimationEvents::CEvent*, NAnimationEvents::CFillEvents>(first, last, f) -- applies the 8-byte functor (out-of-line
//   operator() 0x006FCC80) to every 8-byte animation event of [first, last) and returns it
// Leaf: ??$for_each@PBVCEvent@NAnimationEvents@@VCFillEvents@2@@std@@YI?AVCFillEvents@NAnimationEvents@@PBVCEvent@2@0V12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FCE00, 54 bytes, `ret 0Ch`. Caller: 0x006F9B9C in NAnimationEvents::CManager (0x006F9B50), which
//   walks an event array found through a CVectorMap.
// Identity (wfr3 C16, u31): the STLport 4.6 _algo.h for_each instantiation (stlport/fable_algorithm.h, FABLE_RETAIL_STLP_FOR_EACH_BODY: the
//   body, here instantiated out of line, as the landed 0x008ED510 / 0x008ED4D0), FableWin.pdb
//   ??$for_each@PBVCEvent@NAnimationEvents@@VCFillEvents@2@@std@@YI?AVCFillEvents@NAnimationEvents@@PBVCEvent@2@0V12@@Z, the spelling the
//   landed caller 0x006F9B50 already binds at this address. Its only callee is the functor's operator()(const CEvent&) at 0x006FCC80
//   (FableWin ??RCFillEvents@NAnimationEvents@@QAEXABVCEvent@1@@Z, that row's self). CEvent comes from engine/NAnimationEvents_CEvent.h;
//   the functor (FableWin / Ego_r CFillEvents: Events, EventSymbolMap) has no engine header and is row-local as in the landed target row
//   0x006FCC80; its inline user constructor keeps it non-POD, so the hidden result pointer travels in ecx. Was the descriptive stand-in
//   functor CCollectEventNames over a mutable CEvent* range (??$for_each@PAVCEvent@NAnimationEvents@@VCCollectEventNames@@@std@@...).
// Shape: `push esi ; lea ecx,[esp+18h] ; call` -- element by reference, functor in its argument slot; 8-byte copy-out.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/NAnimationEvents_CEvent.h"

class CSymbolMap;

namespace NAnimationEvents {
class CFillEvents {                                       // Ego_r.pdb: 8 bytes
public:
    std::vector<std::pair<CCharString, float> >* Events;  // +0x00
    const CSymbolMap* EventSymbolMap;                     // +0x04
    CFillEvents(std::vector<std::pair<CCharString, float> >& events, const CSymbolMap& symbols) : Events(&events), EventSymbolMap(&symbols) {}
    void operator()(const CEvent& event);                 // 0x006FCC80
};
}

template NAnimationEvents::CFillEvents __fastcall std::for_each(const NAnimationEvents::CEvent*, const NAnimationEvents::CEvent*, NAnimationEvents::CFillEvents);

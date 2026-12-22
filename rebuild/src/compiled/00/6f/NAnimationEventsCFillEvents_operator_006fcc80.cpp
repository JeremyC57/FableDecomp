// NAnimationEvents::CFillEvents::operator()(const CEvent& event) -- append (symbol name of the event index, event time) to the functor's vector
// Leaf: ??RCFillEvents@NAnimationEvents@@QAEXABVCEvent@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FCC80, 145 bytes, `ret 4`.
// Label correction: catalog "ParticleMorphs_BuildEntry" is propagated; Ego_r.pdb `??RCFillEvents@NAnimationEvents@@`
//   names this body (functor of CManager::GetExtraEvents).
// Callees: CSymbolMap::FindFirstSymbolWithVal 0x009E5090, CCharString copy constructor 0x0099EC30 / destructor
//   0x0099EAE0, vector<pair<CCharString,float> >::_M_insert_overflow 0x006FC130 (same-TU noinline STAND-IN body so the
//   empty tag shares the dead `event` slot).
// Shape: a NAMED pair local `entry(name, event.Time)` (built with the two-argument constructor) pushed back, then
//   destroyed.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "stlport/fable_containers.h"

class CSymbolMap {                                        // retail 0x24 bytes
public:
    class CSymbolInfo { public:
        CCharString GroupName;                                // +0x00
        CCharString EntryName;                                // +0x04
        long Val;                                             // +0x08
    };
    unsigned char _body[0x24];
    const CSymbolInfo* FindFirstSymbolWithVal(long value) const;   // 0x009E5090
};

namespace NAnimationEvents {
class CEvent {                                            // Ego_r.pdb: 8 bytes
public:
    unsigned long Index : 30;                             // +0x00
    unsigned long ExternallyImported : 1;
    unsigned long StopEvent : 1;
    float Time;                                           // +0x04
};

class CFillEvents {                                       // Ego_r.pdb: 8 bytes
public:
    std::vector<std::pair<CCharString, float> >* Events;  // +0x00
    const CSymbolMap* EventSymbolMap;                     // +0x04
    CFillEvents(std::vector<std::pair<CCharString, float> >& events, const CSymbolMap& symbols) : Events(&events), EventSymbolMap(&symbols) {}
    void operator()(const CEvent& event);
};

void CFillEvents::operator()(const CEvent& event)
{
    std::pair<CCharString, float> entry(EventSymbolMap->FindFirstSymbolWithVal(event.Index)->EntryName, event.Time);
    Events->push_back(entry);
}
}
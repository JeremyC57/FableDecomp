// CMessageEventFilter_OccuredBetween::operator()(const CMessageEvent& event) const -- true when the event's time stamp is after MinFrame and no later than MaxFrame
// Leaf: ??RCMessageEventFilter_OccuredBetween@@QBE_NABVCMessageEvent@@@Z
// NF535 (2026-11-30; NF533-2, R489-3): the parameter retyped `CMessageEvent*` -> `const CMessageEvent&` (operator() const, bool result)
//   inside the row-local filter model (the filter class has no engine header; DEBT); the self is now its Ego_r.pdb + FableWin.pdb
//   spelling. The event is the shared engine/CMessageEvent.h (TimeStamp +0x34; was a local `int pad[13]; int timestamp` model) and the
//   filter's members carry their Ego_r.pdb names (CMessageEventFilter_OccuredBetween { long MinFrame; long MaxFrame; }, 8 bytes).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AF180.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMESSAGEEVENT
#include "engine/CMessageEvent.h"

class CMessageEventFilter_OccuredBetween { public:
    long MinFrame;  // +0x00
    long MaxFrame;  // +0x04

    bool operator()(const CMessageEvent& event) const;
};

bool CMessageEventFilter_OccuredBetween::operator()(const CMessageEvent& event) const
{
    long t = event.TimeStamp;
    return t > this->MinFrame && t <= this->MaxFrame;   // the && result materialises an int (`mov eax,1` / `xor eax,eax`), as retail
}

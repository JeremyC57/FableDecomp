// CTCHighlightItem::HandleMessage -- on a message of type 2 (the pickup message), stop the highlight running
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077CDE0 (CTCHighlightItem vtable slot 27).
// Leaf: ?HandleMessage@CTCHighlightItem@@UAEXABVCMessageBase@NTCMessages@@@Z
// Verifier probe (C05): the self on the retail header class; NTCMessages::CMessageBase modelled row-locally (no engine header
// defines it; precedent 0x004C01E0).
#define FABLE_RETAIL_CTCHIGHLIGHTITEM
#include "engine/CTCHighlightItem.h"
namespace NTCMessages {
class CMessageBase {
public:
    virtual void v00();
    virtual long GetType() const;                       // slot 1 (+0x04)
};
}

void CTCHighlightItem::HandleMessage(const NTCMessages::CMessageBase& message)
{
    if (message.GetType() == 2)
        DoStopRunning();
}

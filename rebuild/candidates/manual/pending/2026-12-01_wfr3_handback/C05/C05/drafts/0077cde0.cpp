// CTCHighlightItem::HandleMessage -- on a message of type 2 (the pickup message), stop the highlight running
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077CDE0 (CTCHighlightItem vtable slot 27).
// Leaf: ?HandleMessage@CTCHighlightItem_Methods@@QAEXPAUCMessageBase@@@Z
// Callees: the message's virtual GetType (slot 1), CTCHighlightItem::DoStopRunning @ 0x0077CCA0 (Ego_r.pdb / FableWin.pdb
// ?DoStopRunning@CTCHighlightItem@@IAEXXZ, protected). wfr3 C05: the stand-in callee CTCHighlightItem_Methods::DoHighlightAction gives way
// to the retail branch of engine/CTCHighlightItem.h (FABLE_RETAIL_CTCHIGHLIGHTITEM), whose protected DoStopRunning the derived stand-in
// calls; the self stays the stand-in (NTCMessages::CMessageBase has no engine header).
#define FABLE_RETAIL_CTCHIGHLIGHTITEM
#include "engine/CTCHighlightItem.h"
struct CMessageBase {
    virtual void vf0();
    virtual int GetType();
};

struct CTCHighlightItem_Methods : CTCHighlightItem {
    void HandleMessage(CMessageBase* msg);
};

void CTCHighlightItem_Methods::HandleMessage(CMessageBase* msg)
{
    if (msg->GetType() == 2)
        this->DoStopRunning();
}

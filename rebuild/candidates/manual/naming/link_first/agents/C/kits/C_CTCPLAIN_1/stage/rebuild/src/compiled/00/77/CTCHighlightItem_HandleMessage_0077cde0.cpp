// CTCHighlightItem::HandleMessage(const NTCMessages::CMessageBase& message) -- stops the highlight at the message that the thing was picked up
// Leaf: ?HandleMessage@CTCHighlightItem@@UAEXABVCMessageBase@NTCMessages@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077CDE0, 28 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCHighlightItem::DoStopRunning 0x0077CCA0.
#define FABLE_RETAIL_CTCHIGHLIGHTITEM
#include "engine/CTCHighlightItem.h"
#include "engine/NTCMessages_CMessageBase.h"

void CTCHighlightItem::HandleMessage(const NTCMessages::CMessageBase& message)
{
    if (message.GetType() == 2)
        DoStopRunning();
}

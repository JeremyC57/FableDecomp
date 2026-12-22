// CInstanceFrameMailbox::GetCount() -- the number of waiting messages, read under the mailbox lock
// Leaf: ?GetCount@CInstanceFrameMailbox@@QAEJXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C39770.
// Name: descriptive: CInstance::Update 0x00C38D60 calls it on the frame mailbox at +0x74 before it receives; the queue behind it returns its count from slot 2.
#include "libpk/CInstanceMailboxes.h"

long CInstanceFrameMailbox::GetCount()
{
    PKCProtectionInstance guard(&m_criticalSection);
    return m_pQueue->GetCount();
}

// CInstanceFormatMailbox::CInstanceFormatMailbox(CMessageQueue*, long) -- the queue, its lock and a semaphore that starts at 0.
// Leaf: ??0CInstanceFormatMailbox@@QAE@PAUCMessageQueue@@J@Z
// Flags: /O2 /Oy /W3 /EHsc
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ??0CScriptEntry_00c39450@@QAE@PAX0@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C39450, oracle length 84 bytes.
#define FABLE_RETAIL_CINSTANCEMAILBOX_CTOR
#include "libpk/CInstanceMailboxes.h"
CInstanceFormatMailbox::CInstanceFormatMailbox(CMessageQueue* queue, long maximum)
    : m_pQueue(queue), m_semaphore(0, maximum)
{
}

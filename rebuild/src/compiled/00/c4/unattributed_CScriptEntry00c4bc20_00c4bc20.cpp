// PKCMailbox::PKCMailbox(void* queue, long capacity) -- the critical section, the queue and a semaphore that starts at 0
// Leaf: ??0PKCMailbox@@QAE@PAXJ@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C4BC20.
// Name: libpk/PKCMailbox.h declares this constructor at this address; PKCBufferedReader 0x00C4B300 builds its member at +0x48 with it, and the destructor is 0x00C4BAB0. HEAD had the stand-in CScriptEntry_00c4bc20.
#define FABLE_RETAIL_PKCMAILBOX_BUFFEREDREADER_PASS23
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#include "libpk/PKCMailbox.h"

PKCMailbox::PKCMailbox(void* queue, long capacity)
    : m_criticalSection()
    , m_pQueue(queue)
    , m_semaphore(0, capacity)
{
}

// PKCMailbox<SFileReply>::Receive() -- wait on the semaphore of the items, then take the oldest one from the queue under the mailbox lock; an empty queue is reported
// Leaf: ?Receive@?$PKCMailbox@USFileReply@@@@QAE?AUSFileReply@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1DA30, 241 bytes, thiscall, `ret 4` (the place for the result); built under /EHsc.
// Name: descriptive (libpk stands in no PDB); the message names the file libpk\PKCMailbox.h, line 63. By value as the landed 0x00C49FF0 of the same class.
// Callees: PKCSemaphore::Wait 0x00C2A090, PKCProtectionInstance 0x00C0FFC0 0x00C0FFE0, slots 2 (GetCount) and 0 (Pop) of the queue; of the message:
//   CString::operator<< 0x00C0DEC0 and 0x00C0DF00, ~CString 0x00C0BA40, CDebugBreak 0x00C16750; the hook g_pfnAssertHook 0x0143BB2C.
// Callers: CRemoteLoader::LoadDataFromRemote 0x00C32060 and its twin 0x00C1DF70. The same code for a file request: 0x00C1B030.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CUserMailboxCallback.h"

template<class T> T PKCMailbox<T>::Receive()
{
    m_available.Wait();
    PKCProtectionInstance lock(&m_lock);
    if (!(m_pQueue->GetCount() > 0)) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCMailbox.h" << "(" << (long)63 << ") : " << "the queue is out of step with the mailbox handler" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    return m_pQueue->Pop();
}
template SFileReply PKCMailbox<SFileReply>::Receive();

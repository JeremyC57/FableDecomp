// CStreamCompletionQueue::PostRequest(unsigned char flag, PKCStreamRequest* request) -- record flag in the request (+0x16) and push the request onto the worker queue at +0xC
// Leaf: ?PostRequest@CStreamCompletionQueue@@UAEXEPAUPKCStreamRequest@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C26EC0, thiscall, `ret 8`.
// Identity (descriptive): slot 0 of the non-RTTI vtable 0x012B4030, stored only by the landed constructor
//   CStreamCompletionQueue::CStreamCompletionQueue 0x00C26E90 (an inner link at +4, the worker built over it at +0xC by 0x00C27070,
//   the owner at +0x3C). libpk has no PDB or RTTI, so the class name is descriptive (libpk/CStreamQueues.h).
// Callees: the worker queue's push @ 0x00C27130 (EH-framed: under its scoped lock the request is appended to the vector at
//   +0x18 and the semaphore at +0x28 released; not landed).
// Shape: the flag is a byte argument normalised to bool and stored as a bool member, `test al,al ; setne dl ; mov byte ptr [eax+16h],dl`.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?PostRequest@CVtable_012b4030@@UAEXEPAUPKCStreamRequest@@@Z. The class is that of libpk/CStreamQueues.h.
#include "libpk/CStreamQueues.h"
struct PKCStreamRequest {
    unsigned char _pad00[0x16];
    bool m_flag;                                 // +0x16
};

void CStreamCompletionQueue::PostRequest(unsigned char flag, PKCStreamRequest* request)
{
    request->m_flag = flag != 0;
    m_worker.Push(request);
}
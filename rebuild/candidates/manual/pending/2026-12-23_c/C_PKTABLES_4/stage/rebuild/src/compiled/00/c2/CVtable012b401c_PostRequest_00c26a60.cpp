// CStreamLoadQueue::PostRequest(unsigned char flag, PKCRequest* request) -- record flag in the request (+0x76) and push the request onto the worker queue at +0xC
// Leaf: ?PostRequest@CStreamLoadQueue@@UAEXEPAUPKCRequest@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C26A60, thiscall, `ret 8`.
// Identity (descriptive): slot 0 of the non-RTTI vtable 0x012B401C, stored only by the landed constructor
//   CStreamLoadQueue::CStreamLoadQueue 0x00C26A30 (an inner link at +4, the worker built over it at +0xC by 0x00C26C10,
//   the owner at +0x3C). libpk has no PDB or RTTI, so the class name is descriptive (libpk/CStreamQueues.h).
// Callees: the worker queue's push @ 0x00C26CD0 (EH-framed: under its scoped lock the request is appended to the vector at
//   +0x18 and the semaphore at +0x28 released; not landed).
// Shape: the flag is a byte argument normalised to bool and stored as a short member, `xor edx,edx ; test al,al ; setne dl ; mov word ptr [eax+76h],dx`.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?PostRequest@CVtable_012b401c@@UAEXEPAUPKCRequest@@@Z. The class is that of libpk/CStreamQueues.h.
#include "libpk/CStreamQueues.h"
struct PKCRequest {
    unsigned char _pad00[0x76];
    short m_flag;                                 // +0x76
};

void CStreamLoadQueue::PostRequest(unsigned char flag, PKCRequest* request)
{
    request->m_flag = flag != 0;
    m_worker.Push(request);
}
// CStreamRequestWorker::Push(PKCStreamRequest* message) -- under the scoped queue lock append the message to the pending vector at +0x18, then release the queue's semaphore at +0x28
// Leaf: ?Push@CStreamRequestWorker@@QAEXPAUPKCStreamRequest@@@Z
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?PostMessage@CMailboxQueue_00c27130@@QAEXPAUCMailboxMessage_00c27130@@@Z.
//   The class, its vector and its semaphore come from libpk/CStreamQueues.h, with the critical section as the base (a local class with a local vector before).
// DEF62 insn (2026-12-09, RN62-1): the element vector is std::vector<PKCStreamRequest*> with its out-of-line
//   _Insert_n (0x00C14080), the one spelling that address has; the element base was the made-up CMailboxMessageBase_00c27130.
//   The parameter takes the element type, as the one caller passes it.
// Vendor naming V2 (plan phase 1, header-first): PKCSemaphore comes from the shared libpk/PKCSemaphore.h (was a local copy).
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Vendor naming wave V1 (one address, one name): 0x00C2A150 ?Release@PKCSemaphore@@QAEXXZ (was ?Release@CSemaphore@@QAEXXZ)
// Grade: RELOCATION_MATCH (wave-2 sec6): the Dinkumware two-argument insert(end(), x) (inline in libpk/DinkumwareVector.h, over the
//   called _Insert_n(P, 1, x)) at the call site gives retail's edx temp address and the lea ecx between the
//   count and position pushes
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C27130, length 115 bytes. Flags: /EHsc (the lock lives in EH state 0).
// Callees: PKCProtectionInstance::PKCProtectionInstance(queue) @ 0x00C0FFC0 / ~PKCProtectionInstance @ 0x00C0FFE0 (the 8-byte scoped lock of the landed mailbox-queue bodies,
// e.g. 0x00C48BE0), the vector's _Insert_n(position, count, const T&) @ 0x00C14080 (out of line), PKCSemaphore::Release @ 0x00C2A150.
// Label correction: the manifest's "CEditControlCentre::CreateAndSaveNewLevel" (4 parameters) is a propagated name -- the body takes one
// argument (`ret 4`) and is the post side of a mailbox queue in the 0x00C0..0x00C4 script/thread module; the class is the worker its constructor names
// (twin @ 0x00C26CD0: same body, a different element type, so a different insert instantiation).
// Shape: `insert(end(), x)` on the Dinkumware vector (the empty allocator word at +0x18, _Last at +0x20) written at the call site:
// _Last is read through `this` (esi) before the vector address goes to ecx (a push_back member wrapper reads it through ecx); the element is handed over as a temporary (the cast; without it the function is 107 bytes), which VC homes
//  in the argument's own dead slot (`mov eax,[esp+1Ch] ; lea edx,[esp+1Ch] ; mov [esp+20h],eax`);
// the EH state-0 store is scheduled among the pushes; the semaphore member's Release, then the lock's destructor at state -1.
// Flags: /EHsc
#define FABLE_RETAIL_CSTREAMQUEUES_WORKER_MEMBERS
#define FABLE_RETAIL_DINKUMWARE_VECTOR_INSERT
#include "libpk/CStreamQueues.h"

void CStreamRequestWorker::Push(PKCStreamRequest* request)
{
    PKCProtectionInstance lock(this);
    m_requests.insert(m_requests.end(), (PKCStreamRequest*)(void*)request);
    m_semaphore.Release();
}

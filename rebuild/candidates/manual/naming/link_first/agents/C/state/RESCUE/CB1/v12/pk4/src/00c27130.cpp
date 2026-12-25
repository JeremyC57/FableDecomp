// CStreamRequestWorker::Push(PKCStreamRequest* message) -- under the scoped queue lock append the message to the pending vector at +0x18, then release the queue's semaphore at +0x28
// Leaf: ?Push@CStreamRequestWorker@@QAEXPAUPKCStreamRequest@@@Z
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?PostMessage@CMailboxQueue_00c27130@@QAEXPAUCMailboxMessage_00c27130@@@Z.
// DEF62 insn (2026-12-09, RN62-1): the local VC6-style vector template is now std::vector<PKCStreamRequest*> with its out-of-line
//   _Insert_n (0x00C14080), the one spelling that address has; the element base was the made-up CMailboxMessageBase_00c27130.
//   The parameter takes the element type, as the one caller passes it.
// Vendor naming V2 (plan phase 1, header-first): PKCSemaphore comes from the shared libpk/PKCSemaphore.h (was a local copy).
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Vendor naming wave V1 (one address, one name): 0x00C2A150 ?Release@PKCSemaphore@@QAEXXZ (was ?Release@CSemaphore@@QAEXXZ)
// Grade: RELOCATION_MATCH (wave-2 sec6): the VC6 Dinkumware two-argument insert(end(), x) (inline: off = P - begin();
//   insert(P, 1, x); return begin() + off) at the call site gives retail's edx temp address and the lea ecx between the
//   count and position pushes
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C27130, length 115 bytes. Flags: /EHsc (the lock lives in EH state 0).
// Callees: PKCProtectionInstance::PKCProtectionInstance(queue) @ 0x00C0FFC0 / ~PKCProtectionInstance @ 0x00C0FFE0 (the 8-byte scoped lock of the landed mailbox-queue bodies,
// e.g. 0x00C48BE0), the VC6 vector's insert(position, count, const T&) @ 0x00C14080 (out of line), PKCSemaphore::Release @ 0x00C2A150.
// Label correction: the manifest's "CEditControlCentre::CreateAndSaveNewLevel" (4 parameters) is a propagated name -- the body takes one
// argument (`ret 4`) and is the post side of a mailbox queue in the 0x00C0..0x00C4 script/thread module; the class is the worker its constructor names
// (twin @ 0x00C26CD0: same body, a different element type, so a different insert instantiation).
// Shape: `insert(end(), 1, x)` on the VC6 Dinkumware vector (the empty allocator word at +0x18, _Last at +0x20) written at the call site:
// _Last is read through `this` (esi) before the vector address goes to ecx (a push_back member wrapper reads it through ecx); the element is handed over as a temporary (the cast), which VC homes
//  in the argument's own dead slot (`mov eax,[esp+1Ch] ; lea edx,[esp+1Ch] ; mov [esp+20h],eax`);
// the EH state-0 store is scheduled among the pushes; the semaphore member's Release, then the lock's destructor at state -1.
// Flags: /EHsc
struct CStreamRequestWorker;

#include "libpk/PKCProtectionInstance.h"

#include "libpk/PKCSemaphore.h"

struct PKCStreamRequest {                          // the queue element (was CMailboxMessageBase_00c27130)
    long m_id;
};


namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> >
class vector {                              // Dinkumware vector: allocator word, _First, _Last, _End
public:
    unsigned char m_allocator[4];
    T* _First;
    T* _Last;
    T* _End;
    void _Insert_n(T* position, unsigned int count, const T& x);   // 0x00C14080
    T* begin() { return _First; }
    T* end() { return _Last; }
    T* insert(T* position, const T& x) { unsigned int off = position - begin(); _Insert_n(position, 1, x); return begin() + off; }
    void push_back(const T& x) { insert(end(), x); }
};
}

struct CStreamRequestWorker {
    unsigned char _pad[0x18];
    std::vector<PKCStreamRequest*> m_pending;   // +0x18
    PKCSemaphore m_semaphore;                  // +0x28
    void Push(PKCStreamRequest* message);
};

void CStreamRequestWorker::Push(PKCStreamRequest* message)
{
    PKCProtectionInstance lock((PKCCriticalSection*)this);
    m_pending.insert(m_pending.end(), (PKCStreamRequest*)(void*)message);
    m_semaphore.Release();
}
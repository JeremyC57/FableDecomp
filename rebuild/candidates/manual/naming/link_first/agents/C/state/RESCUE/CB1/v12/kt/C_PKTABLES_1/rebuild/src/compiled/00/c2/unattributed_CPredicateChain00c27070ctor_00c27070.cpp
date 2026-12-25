// CStreamRequestWorker::CStreamRequestWorker(void*) -- EH-framed constructor: the base built out of line (@ 0x00C1C810, state 0), the member at +0x18 zeroed inline (words +4..+0xc, state 1), the member at +0x28 built with (0, 30000) (@ 0x00C29FC0, state 2), the node pointer at +0x2c zeroed, then a 0x20-byte node allocated (`new`, state 3) and built inline (base @ 0x00C2A230 with 0x3000, vtable 0x012B4024, the argument, the two members and `this` at +0x10..+0x1c), stored at +0x2c and registered (@ 0x00C2A270)
// Name: the member at +0x18 is the std::vector<PKCStreamRequest*> whose destructor the clean-up code calls (0x00C14460).
// Leaf: ??0CStreamRequestWorker@@QAE@PAUCLink_012b402c@@@Z
// Naming (R1, 2026-12-24): the self was ??0CPredicateChain_00c27070@@QAE@PAX@Z.
// Flags: /O2 /Oy /W3 /EHsc
// Vendor naming V2 (plan phase 1, header-first): PKCSemaphore comes from the shared libpk/PKCSemaphore.h (was a local copy).
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Vendor naming wave V1 (one address, one name): 0x00C1C810 ??0PKCCriticalSection@@QAE@XZ (was ??0CPredicateBase_00c27070@@QAE@XZ)
// Naming (naming wave 21, DECISIONS_W20_RESOLVED): the member built out of line @ 0x00C29FC0 is the landed PKCSemaphore (PKCSemaphore::PKCSemaphore(long initialCount, long maximumCount), file .\PKCSemaphore.cpp; dtor 0x00C29FB0); the stand-in spelling is gone.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C27070, oracle length 187 bytes. Built under /EHsc.
// Retail bytes:  ... call CBase::CBase ; xor esi,esi ; lea ebp,[edi+18h] ; mov [esp+20h],esi ; mov [ebp+4],esi ; mov [ebp+8],esi ; mov [ebp+0Ch],esi ; push 7530h ; lea ebx,[edi+28h] ; push esi ; mov ecx,ebx ; mov byte ptr [esp+28h],1 ; call CTimer::CTimer ; push 20h ; mov byte ptr [esp+24h],2 ; mov [edi+2Ch],esi ; call operator new ; mov esi,eax ; add esp,4 ; mov [esp+14h],esi ; test esi,esi ; mov byte ptr [esp+20h],3 ; je null ; push 3000h ; mov ecx,esi ; call CNodeBase::CNodeBase ; mov eax,[esp+28h] ; mov dword ptr [esi],012B4024h ; mov [esi+10h],eax ; mov [esi+14h],ebx ; mov [esi+18h],edi ; mov [esi+1Ch],ebp ; mov ecx,esi ; jmp reg ; null: xor ecx,ecx ; reg: mov byte ptr [esp+20h],2 ; mov [edi+2Ch],ecx ; call CNode::StartThread ; ...
// The twin of 0x00C26C10 (a different node vtable). The class stores no vtable of its own (the base's store is the only one). The manifest label
// is a description; the classes are named by address.
struct CStreamRequestWorker;
#include "libpk/PKCProtectionInstance.h"

struct PKCStreamRequest;
#define FABLE_RETAIL_DINKUMWARE_VECTOR_DTOR_DECL
#include "libpk/DinkumwareVector.h"

#include "libpk/PKCSemaphore.h"

class PKCThread { public:                // 16 bytes, polymorphic
    virtual void v00();
    unsigned char _body[0xc];
    PKCThread(void* params);     // 0x00C2A230
};

struct CAsyncThreadLauncher : public PKCThread {   // vtable 0x012B4024, 0x20 bytes
    void* m_pTarget;                       // +0x10
    PKCSemaphore* m_pTimer;             // +0x14
    CStreamRequestWorker* m_pOwner;    // +0x18
    std::vector<PKCStreamRequest*>* m_pSlots;          // +0x1c
    CAsyncThreadLauncher(void* target, PKCSemaphore* timer, CStreamRequestWorker* owner, std::vector<PKCStreamRequest*>* slots)
        : PKCThread((void*)0x3000), m_pTarget(target), m_pTimer(timer), m_pOwner(owner), m_pSlots(slots) { }
    void StartThread();                       // 0x00C2A270
};

struct CStreamRequestWorker : PKCCriticalSection {
    std::vector<PKCStreamRequest*> m_slots;            // +0x18
    PKCSemaphore m_timer;               // +0x28
    CAsyncThreadLauncher* m_pNode;          // +0x2c
    CStreamRequestWorker(struct CLink_012b402c* target);
};

CStreamRequestWorker::CStreamRequestWorker(struct CLink_012b402c* target)
    : PKCCriticalSection(), m_slots(), m_timer(0, 30000), m_pNode(0)
{
    m_pNode = new CAsyncThreadLauncher(target, &m_timer, this, &m_slots);
    m_pNode->StartThread();
}
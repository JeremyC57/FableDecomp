// Leaf: ?InitializeAndDispatch@CAIStateGroup_00c1df70@@QAE_NPAX000@Z
// Flags: /O2 /Oy /W3 /EHsc
// CAIStateGroup_00c1df70::InitializeAndDispatch(a, b, c, d) -- EH-framed: a request is built on the frame (head @ 0x00C1DD50, its part at +0x10 from the request and flag 1 @ 0x00C1D9D0; destructor @ 0x00C1DCE0, state 0) with a 12-byte dispatch functor (vtable 0x012B32CC, the part and the group's target at +0, both stores scheduled among the pushes); the target's slot-1 virtual takes the four arguments, 0 and the functor; false when it fails (request destroyed), otherwise the flag of the part's 8-byte result record (@ 0x00C1DA30) is returned
// Vendor naming wave V1 (one address, one name): 0x00C1DCE0 ??1CReplyMailbox@@QAE@XZ (was ??1CRequest_00c1df70@@QAE@XZ)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1DF70, oracle length 211 bytes. Built under /EHsc.
// Retail bytes:  ... sub esp,44h ; push esi ; mov esi,ecx ; lea ecx,[esp+18h] ; call CHead::CHead ; push 1 ; lea eax,[esp+1Ch] ; push eax ; lea ecx,[esp+30h] ; call CPart::CPart ; mov ecx,[esi] ; lea edx,[esp+28h] ; mov [esp+10h],edx ; lea edx,[esp+0Ch] ; push edx ; mov edx,[esp+68h] ; push 0 ; push edx ; ... mov dword ptr [esp+20h],12B32CCh ; mov [esp+28h],ecx ; mov eax,[ecx] ; push edx ; mov dword ptr [esp+68h],0 ; call [eax+4] ; test al,al ; pop esi ; jne ok ; lea ecx,[esp+14h] ; mov dword ptr [esp+4Ch],-1 ; call CRequest::~CRequest ; xor al,al ; ... ret 10h ; ok: push ebx ; lea eax,[esp+4] ; push eax ; lea ecx,[esp+2Ch] ; call CPart::GetResult ; mov bl,[esp+4] ; lea ecx,[esp+18h] ; mov dword ptr [esp+50h],-1 ; call CRequest::~CRequest ; ... mov al,bl ; pop ebx ; ... ret 10h
// The manifest label is propagated; the classes are named by address.
// The reply queue, the mailbox over it and the callback are those of libpk/CUserMailboxCallback.h.
#define FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#define FABLE_RETAIL_IUSERCALLBACK_NOVTABLE
#include "libpk/CUserMailboxCallback.h"
#include "libpk/PKCOneShotQueue.h"

struct CReplyMailbox {
    PKCOneShotQueue<SFileReply> m_queue;   // +0x00
    PKCMailbox<SFileReply> m_mailbox;      // +0x10
    CReplyMailbox() : m_mailbox(reinterpret_cast<PKCQueue<SFileReply>*>(&m_queue), 1) { }
    ~CReplyMailbox();                      // 0x00C1DCE0
};

struct ITarget_00c1df70 {
    virtual void Slot0();
    virtual bool Dispatch(void* a, void* b, void* c, void* d, void* e, CUserMailboxCallback* callback);   // slot 1
};

struct CAIStateGroup_00c1df70 {
    ITarget_00c1df70* m_pTarget;           // +0
    bool InitializeAndDispatch(void* a, void* b, void* c, void* d);
};

bool CAIStateGroup_00c1df70::InitializeAndDispatch(void* a, void* b, void* c, void* d)
{
    CReplyMailbox request;
    CUserMailboxCallback callback(&request.m_mailbox, reinterpret_cast<CAudioFile*>(m_pTarget));
    if (!m_pTarget->Dispatch(a, b, c, d, 0, &callback))
        return false;
    SFileReply reply = request.m_mailbox.Receive();
    return reply.m_bSuccess;
}

// PKCMailbox::Receive(T* item) -- EH-framed, PKCMailbox<SFileReply>: waits on the item semaphore at +0x1c (@ 0x00C2A090), then under the mailbox lock (PKCProtectionInstance over the +0 section) warns and breaks unless the queue at +0x18 holds an item (virtual GetCount, slot 2), pops it into *item (virtual Pop, slot 0) and returns item
// Leaf: ?Receive@?$PKCMailbox@USFileReply@@@@QAE?AUSFileReply@@XZ
// Vendor naming V2 (plan phase 1, header-first): PKCSemaphore comes from the shared libpk/PKCSemaphore.h (was a local copy).
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1DA30, 241 bytes, thiscall `ret 4`, returns its argument; built under /EHsc.
// Retail bytes:  (EH prologue) ; sub esp,10h ; push esi ; mov esi,ecx ; lea ecx,[esi+1Ch] ; call PKCSemaphore::Wait ; push esi ; lea ecx,[esp+10h] ; call PKCProtectionInstance::PKCProtectionInstance ; mov ecx,[esi+18h] ; mov eax,[ecx] ; mov dword ptr [esp+1Ch],0 ; call [eax+8] ; test eax,eax ; ja pop ; (CString warning ".PKCMailbox.h(63) : the queue is out of step with the mailbox handler" through operator<< 0x00C0DEC0/0x00C0DF00, the hook 0x0143BB2C, ~CString 0x00C0BA40, CDebugBreak 0x00C16750) ; pop: mov ecx,[esi+18h] ; mov esi,[item] ; mov edx,[ecx] ; push esi ; call [edx] ; lea ecx,[esp+0Ch] ; mov dword ptr [esp+1Ch],-1 ; call ~PKCProtectionInstance ; ... mov eax,esi ; ... ret 4
// Naming: was landed as MailboxQueue_DispatchMessage (_global) (a propagated autoname over address-named classes CMailbox / CQueueLock /
//   CSemaphore / CDebugStream); the body is the one that names libpk's PKCMailbox.h (line 63). The `ja` is an unsigned
//   `GetCount() > 0`. Its byte-identical twin is PKCMailbox<SFileRequest>::Receive 0x00C1B030 (relocations aside). The caller is the 0x00C1DF70 synchronous request (call 0x00C1E015), on a CReplyMailbox's +0x10 mailbox.
// Family (sweep1, 2026-10-25): libpk's synchronous reply channel in the PKCASyncFileReader TU. CReplyMailbox (descriptive,
//   0x30 bytes, non-polymorphic) = a PKCOneShotQueue<SFileReply> at +0 (vtable 0x012B332C = Pop 0x00C1DD70 / Push
//   0x00C1DE50, whose traces name "d:\dev\audio\ver_fable_1.5_b\libpk\PKCOneShotQueue.h" with "Nothing to return!" /
//   "Already filled this queue!", GetCount 0x00C1DF30, IsFull 0x00C1DF40) and the PKCMailbox<SFileReply> over it at
//   +0x10 (capacity 1). The caller 0x00C1DF70 builds one on the stack, hands &m_mailbox to a request (vtable 0x012B32CC,
//   whose Reply 0x00C1DB60 sends an 8-byte SFileReply {bool, long} and warns "Cannot reply to the user mailbox" from
//   PKCASyncFileReader.h) and blocks in the mailbox Receive 0x00C1DA30. PKCOneShotQueue.h / PKCMailbox.h /
//   PKCStaticQueue.h traces recur in 6 / 7+ / 4 bodies, so the three are templates over the item type; PKCQueue<T> is
//   the descriptive name of their 4-pure-slot interface (an all-_purecall vtable 0x012B32BC sits in this TU). No PDB
//   covers libpk. PKCCriticalSection 0x00C1C810/0x00C1C820 and PKCSemaphore 0x00C29FC0/0x00C29FB0 are the sweep's
//   lock family (as in PKCMailbox<SFileRequest> 0x00C1AFD0).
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

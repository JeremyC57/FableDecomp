// PKCMailbox<SDecoderMessage>::Receive() -- EH-framed by-value pop (the manifest's "PKCMailbox_ProcessMessage" is propagated): the counting semaphore at +0x1c is acquired (@ 0x00C2A090), the mailbox's own section held through a PKCProtectionInstance (@ 0x00C0FFC0 / 0x00C0FFE0, state 1); an empty queue (slot 2 count, unsigned) raises the warning at PKCMailbox.h line 63 (MFC-style string in a nested block, assert hook at 0x0143BB2C, the CDebugBreak temporary on a free frame byte), then the queue's slot-0 virtual pops the message straight into the hidden result (its constructed flag at +0xc set before the lock is released)
// Leaf: ?Receive@?$PKCMailbox@USDecoderMessage@@@@QAE?AUSDecoderMessage@@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Vendor naming V2 (plan phase 1, header-first): PKCSemaphore comes from the shared libpk/PKCSemaphore.h (was a local copy).
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Vendor naming wave V1 (one address, one name): 0x00C2A090 ?Wait@PKCSemaphore@@QAEXXZ (was ?Acquire@CSemaphore_00c48860@@QAEXXZ)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C48860, oracle length 254 bytes. Built under /EHsc.
// Retail bytes:  ... sub esp,14h ; push esi ; mov esi,ecx ; lea ecx,[esi+1Ch] ; mov dword ptr [esp+0Ch],0 ; call PKCSemaphore::Wait ; push esi ; lea ecx,[esp+14h] ; call PKCProtectionInstance::PKCProtectionInstance ; mov ecx,[esi+18h] ; mov eax,[ecx] ; mov dword ptr [esp+20h],1 ; call [eax+8] ; test eax,eax ; ja pop ; mov ecx,[_afxPchNil] ; mov [esp+8],ecx ; mov edx,offset "d:\dev\audio\ver_fable_1.5_b\libpk\PKCMailbox.h" ; lea ecx,[esp+8] ; mov byte ptr [esp+20h],2 ; call operator<< ; ... mov edx,3Fh ; ... call operator<<(long) ; ... call operator<< (text) ; ... call operator<< ("\n") ; mov eax,[g_pfnAssertHook] ; test eax,eax ; je skip ; mov ecx,[esp+8] ; call eax ; skip: lea ecx,[esp+8] ; mov byte ptr [esp+20h],1 ; call ~CString ; lea ecx,[esp+7] ; call CDebugBreak::CDebugBreak ; pop: mov ecx,[esi+18h] ; mov esi,[esp+28h] ; mov edx,[ecx] ; push esi ; call [edx] ; lea ecx,[esp+10h] ; mov dword ptr [esp+0Ch],1 ; mov byte ptr [esp+20h],0 ; call ~PKCProtectionInstance ; ... mov eax,esi ; ... ret 4
// Its counterpart is Send 0x00C48960.
#include "libpk/PKCProtectionInstance.h"
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"

#include "libpk/CASyncDecoder.h"

template<class T> T PKCMailbox<T>::Receive()
{
    m_available.Wait();
    PKCProtectionInstance lock(&m_lock);
    if (!(m_pQueue->GetCount() > 0)) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCMailbox.h" << "(" << 63L << ") : " << "the queue is out of step with the mailbox handler" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    return m_pQueue->Pop();
}
template SDecoderMessage PKCMailbox<SDecoderMessage>::Receive();

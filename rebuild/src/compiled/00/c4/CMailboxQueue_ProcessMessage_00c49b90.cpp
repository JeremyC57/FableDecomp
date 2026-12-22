// PKCMailbox<CCodaFrame*>::Send(item) -- under the mailbox lock: 1 when the queue is full (slot 3); else signal the item semaphore, push the item (slot 1) and return 0.
// Leaf: ?Send@?$PKCMailbox@PAVCCodaFrame@@@@QAEJPBQAVCCodaFrame@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C49B90, oracle length 155 bytes.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push esi ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov ecx,[esi+18h] ; mov eax,[ecx] ; mov dword ptr [esp+14h],0 ; call [eax+0Ch] ; test eax,eax ; je E ; lea ecx,[esp+4] ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov eax,1 ; pop esi ; mov ecx,[esp+8] ; mov fs:[0],ecx ; add esp,14h ; ret 4 ; E: lea ecx,[esi+1Ch] ; call PKCSemaphore::Release ; mov ecx,[esi+18h] ; mov eax,[message] ; mov edx,[ecx] ; push eax ; call [edx+4] ; lea ecx,[esp+4] ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; xor eax,eax ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret 4
// Class: PKCMailbox<CCodaFrame*> of libpk/PKCMailbox.h, the mailbox of free frames at CCodaFrameStreamer +0x1c; descriptive (no PDB covers libpk).
// The same body for a file request is the landed 0x00C1B130.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"
#include "libpk/PKCProtectionInstance.h"

template<class T> long PKCMailbox<T>::Send(const T* item)
{
    PKCProtectionInstance lock(&m_lock);
    if (m_pQueue->IsFull())
        return 1;
    m_available.Release();
    m_pQueue->Push(item);
    return 0;
}

template long PKCMailbox<CCodaFrame*>::Send(CCodaFrame* const*);

// PKCMailbox<CCodaFrame*>::PKCMailbox(queue, capacity) -- the critical section at +0, the queue at +0x18, a semaphore of 0 items out of `capacity` at +0x1c.
// Leaf: ??0?$PKCMailbox@PAVCCodaFrame@@@@QAE@PAV?$PKCQueue@PAVCCodaFrame@@@@J@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C49B30, oracle length 84 bytes.
// Retail bytes:  (EH prologue) ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; call CBase::CBase ; mov ecx,[esp+1Ch] ; mov eax,[esp+18h] ; push ecx ; push 0 ; lea ecx,[esi+0x1c] ; mov dword ptr [esp+18h],0 ; mov [esi+0x18],eax ; call CMember::CMember ; mov ecx,[esp+8] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret 8
// Class: PKCMailbox<CCodaFrame*> of libpk/PKCMailbox.h, the mailbox of free frames at CCodaFrameStreamer +0x1c; descriptive (no PDB covers libpk).
// Called by the streamer's constructor 0x00C49820; the same body for a file request is the landed 0x00C1AFD0.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"

template<class T> PKCMailbox<T>::PKCMailbox(PKCQueue<T>* queue, long capacity)
    : m_lock(), m_pQueue(queue), m_available(0, capacity)
{
}

template PKCMailbox<CCodaFrame*>::PKCMailbox(PKCQueue<CCodaFrame*>*, long);

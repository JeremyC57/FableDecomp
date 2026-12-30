// PKCMailbox<SDecoderMessage>::PKCMailbox(queue, capacity) -- EH-framed: the lock @ 0x00C1C810, the queue at +0x18, the semaphore at +0x1C built from (0, capacity)
// Leaf: ??0?$PKCMailbox@USDecoderMessage@@@@QAE@PAV?$PKCQueue@USDecoderMessage@@@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C48800, oracle length 84 bytes.
// Retail bytes:  (EH prologue) ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; call PKCCriticalSection::PKCCriticalSection ; mov ecx,[esp+1Ch] ; mov eax,[esp+18h] ; push ecx ; push 0 ; lea ecx,[esi+0x1c] ; mov dword ptr [esp+18h],0 ; mov [esi+0x18],eax ; call PKCSemaphore::PKCSemaphore ; mov ecx,[esp+8] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret 8
// Form: as row 0x00C1D9D0 (the same template function, other types), shared headers.
// Flags: /EHsc
struct SDecoderMessage;
#define FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#include "libpk/PKCMailbox.h"

template<class T> PKCMailbox<T>::PKCMailbox(PKCQueue<T>* queue, long capacity)
    : m_lock(), m_pQueue(queue), m_available(0, capacity)
{
}

template PKCMailbox<SDecoderMessage>::PKCMailbox(PKCQueue<SDecoderMessage>*, long);

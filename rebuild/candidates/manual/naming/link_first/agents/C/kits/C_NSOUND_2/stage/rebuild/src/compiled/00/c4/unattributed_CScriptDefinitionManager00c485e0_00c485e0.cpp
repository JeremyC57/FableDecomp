// Leaf: ??0CASyncDecoderWorker@@QAE@XZ
// Flags: /EHsc
// CASyncDecoderWorker::CASyncDecoderWorker() -- EH-framed constructor: own class table (0x012B8034), the queue at +4 built out of line with 8 (@ 0x00C48F80), then its mailbox at +0x18 built from (&queue, 8) (@ 0x00C48800)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C485E0, oracle length 86 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; push edi ; lea edi,[esi+4] ; push 8 ; mov ecx,edi ; mov [esp+0Ch],esi ; mov dword ptr [esi],offset vtable ; call PKCStaticQueue::PKCStaticQueue ; push 8 ; push edi ; lea ecx,[esi+18h] ; mov dword ptr [esp+1Ch],0 ; call PKCMailbox::PKCMailbox ; mov ecx,[esp+0Ch] ; pop edi ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// The queue's address is kept in edi because the mailbox is built from it; EH state 0 is entered once the queue exists.
// The manifest label is propagated; class and members are descriptive.
#include "libpk/CASyncDecoder.h"

CASyncDecoderWorker::CASyncDecoderWorker()
    : m_queue(8), m_requests(&m_queue, 8)
{
}

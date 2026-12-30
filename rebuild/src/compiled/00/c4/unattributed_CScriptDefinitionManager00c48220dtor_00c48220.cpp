// CASyncDecoderWorker::~CASyncDecoderWorker() -- EH-framed destructor: own class table (0x012B8034), the mailbox at +0x18 destroyed inline (its semaphore at +0x34 @ 0x00C29FB0 at state 1, its lock @ 0x00C1C820 at state 0), then the queue at +4 destroyed out of line (@ 0x00C48DB0)
// Leaf: ??1CASyncDecoderWorker@@QAE@XZ
// Flags: /EHsc
// Vendor naming V2 (plan phase 1, header-first): PKCSemaphore comes from the shared libpk/PKCSemaphore.h (was a local copy).
// Vendor naming wave V1 (one address, one name): 0x00C1C820 ??1PKCCriticalSection@@QAE@XZ (was ??1CFirst_00c48220@@QAE@XZ); 0x00C29FB0 ??1PKCSemaphore@@QAE@XZ (was ??1CSecond_00c48220@@QAE@XZ)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C48220, oracle length 111 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push edi ; mov [esp+8],esi ; mov dword ptr [esi],offset vtable ; lea edi,[esi+18h] ; mov dword ptr [esp+18h],0 ; mov [esp+0Ch],edi ; lea ecx,[edi+1Ch] ; mov byte ptr [esp+18h],1 ; call ~PKCSemaphore ; mov ecx,edi ; mov byte ptr [esp+18h],0 ; call ~PKCCriticalSection ; lea ecx,[esi+4] ; mov dword ptr [esp+18h],-1 ; call ~PKCStaticQueue ; mov ecx,[esp+10h] ; pop edi ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret
// The destructor counterpart of the constructor at 0x00C485E0 (same class table): the mailbox's implicit
// destructor is inlined (its address kept in edi and the frame). The manifest label is propagated.
#include "libpk/CASyncDecoder.h"

CASyncDecoderWorker::~CASyncDecoderWorker()
{
}

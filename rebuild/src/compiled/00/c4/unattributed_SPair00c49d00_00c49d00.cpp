// CLockedRingBuffer::~CLockedRingBuffer() -- free the frame slots, then the critical section.
// Leaf: ??1CLockedRingBuffer@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C49D00, oracle length 80 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; mov eax,[esi+1Ch] ; push eax ; mov dword ptr [esp+14h],0 ; call Release ; add esp,4 ; mov ecx,esi ; mov dword ptr [esp+10h],-1 ; call ~CFirst ; mov ecx,[esp+8] ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// Class: CLockedRingBuffer of libpk/CCodaFrameStreamer.h (Push 0x00C49D50, Pop 0x00C4A0E0): the streamer's frames in flight at +0x48; descriptive.
// Called for the member at +0x48 by the streamer's destructor 0x00C49650.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#define FABLE_RETAIL_CCODAFRAMESTREAMER_DESTRUCTOR
#include "libpk/CCodaFrameStreamer.h"

void __cdecl operator delete[](void* block);          // 0x00BFEB1C (MSVCR71 import thunk)

CLockedRingBuffer::~CLockedRingBuffer()
{
    delete[] m_pSlots;
}

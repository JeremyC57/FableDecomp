// CLockedRingBuffer::CLockedRingBuffer(capacity) -- the critical section at +0, then `capacity` frame slots, none in use.
// Leaf: ??0CLockedRingBuffer@@QAE@J@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C49C90, oracle length 98 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; call CBase::CBase ; mov eax,[count] ; mov [esi+18h],eax ; shl eax,2 ; push eax ; mov dword ptr [esp+14h],0 ; call Allocate ; mov ecx,[esp+0Ch] ; mov [esi+1Ch],eax ; add esp,4 ; mov dword ptr [esi+20h],0 ; mov dword ptr [esi+24h],0 ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret 4
// Class: CLockedRingBuffer of libpk/CCodaFrameStreamer.h (Push 0x00C49D50, Pop 0x00C4A0E0): the streamer's frames in flight at +0x48; descriptive.
// Was CFrameStack, a second name of the same member.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#define FABLE_RETAIL_CCODAFRAMESTREAMER_CONSTRUCTOR
#include "libpk/CCodaFrameStreamer.h"

void* __cdecl operator new[](unsigned int size);      // 0x00BFEB22 (MSVCR71 import thunk)

CLockedRingBuffer::CLockedRingBuffer(long capacity)
{
    m_capacity = capacity;
    m_pSlots = new CCodaFrame*[capacity];
    m_count = 0;
    m_tail = 0;
}

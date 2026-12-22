// PKCHandleBasedMemoryPool::~PKCHandleBasedMemoryPool() -- releases the pool's buffer (0x00C27E60), then its members: the name string at +0x450 (0x00C0BA40), the handle vector at +0x43C (freed inline) and the default failure handler at +0x34 (vftable 0x012B37FC)
// Leaf: ??1PKCHandleBasedMemoryPool@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C287E0, oracle length 136 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; mov dword ptr [esi],offset vtable ; mov dword ptr [esp+10h],2 ; call Cleanup ; lea ecx,[esi+450h] ; mov byte ptr [esp+10h],1 ; call ~CMember ; mov eax,[esi+440h] ; test eax,eax ; je skip ; push eax ; call operator delete ; add esp,4 ; skip: mov ecx,[esp+8] ; mov dword ptr [esi+440h],0 ; mov dword ptr [esi+444h],0 ; mov dword ptr [esi+448h],0 ; mov dword ptr [esi+34h],offset base2vtable ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// Name: descriptive (libpk has no PDB or RTTI). It stores vftable 0x012B4098, as the landed constructor 0x00C28AE0 does, and destroys the same members.
// Shape: the vector's release calls a non-throwing operator delete, so no further EH state is stored. The unwind funclet 0x012134AB (`add ecx,43Ch ; jmp 0x00C29CA0`)
//   calls the out-of-line copy of the vector's destructor, 0x00C29CA0.
#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

PKCHandleBasedMemoryPool::~PKCHandleBasedMemoryPool()
{
    ReleaseBuffer();
}

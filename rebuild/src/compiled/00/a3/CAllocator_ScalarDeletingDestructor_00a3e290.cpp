// LHA::CAllocator::`scalar deleting destructor'(unsigned int) -- the inline empty destructor puts the class table back, then operator delete when bit 0 is set
// Leaf: ??_GCAllocator@LHA@@UAEPAXI@Z
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ??_GCAllocator@@UAEPAXI@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E290, 31 bytes, slot 0 of the class table 0x0129D264 (RTTI .?AVCAllocator@LHA@@).
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset CAllocator::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Table (kit C_PKTABLES_1): 0x0129D264 has three slots, 0 this function, 1 Malloc and 2 Free, both pure (0x00BFEA08); the row had a local class with the destructor alone.
#include "engine/LHA_CAllocator.h"

namespace {
// Fidelity: scaffolding, not retail: the call of the inline destructor makes the compiler write the class table and this function.
void EmitAllocatorDestructor(LHA::CAllocator* allocator)
{
    allocator->LHA::CAllocator::~CAllocator();
}
}

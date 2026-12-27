// CBBBSoundPhysicalAllocator::`scalar deleting destructor'(unsigned int) -- the base's empty destructor puts the table 0x0129D264 back, then operator delete when bit 0 is set
// Leaf: ??_GCBBBSoundPhysicalAllocator@@UAEPAXI@Z
// Naming (kit C_SOUNDMGR_1, 2026-12-25): the self was ??_GCAllocator@@UAEPAXI@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3F9E0, 31 bytes, slot 0 of the class table 0x0129D2A4 (RTTI .?AVCBBBSoundPhysicalAllocator@@), its only reference.
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset LHA::CAllocator::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Table (kit C_SOUNDMGR_1): the row had a local class CAllocator with one slot, on the base's table 0x0129D264, which has three.
#include "engine/CBBBSoundAllocator.h"

namespace {
// Fidelity: scaffolding, not retail: the object built here makes the compiler write the class table and this function.
void* MakeCBBBSoundPhysicalAllocator()
{
    return new CBBBSoundPhysicalAllocator;
}
}

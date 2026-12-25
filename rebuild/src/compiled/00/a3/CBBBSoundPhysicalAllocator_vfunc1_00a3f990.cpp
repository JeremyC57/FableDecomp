// CBBBSoundPhysicalAllocator::Malloc(unsigned int size) -- slot 1 of the class table 0x0129D2A4: the C library's malloc
// Leaf: ?Malloc@CBBBSoundPhysicalAllocator@@UAEPAXI@Z
// Naming (kit C_SOUNDMGR_1, 2026-12-25): the self was ?vfunc_1@CBBBSoundPhysicalAllocator@@QAEPAXPAX@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3F990, 16 bytes. Name: Malloc is slot 1 of the base LHA::CAllocator in Ego_r.pdb and FableWin.pdb; the class is RTTI's.
// Retail bytes:  mov eax, dword ptr [esp + 4] ; push eax ; call 0xbfea0e ; add esp, 4 ; ret 4
#include "engine/CBBBSoundAllocator.h"
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E (MSVCR71)

void* CBBBSoundPhysicalAllocator::Malloc(unsigned int size)
{
    return malloc(size);
}

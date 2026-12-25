// CBBBSoundPhysicalAllocator::Free(void* block) -- slot 2 of the class table 0x0129D2A4: the C library's free
// Leaf: ?Free@CBBBSoundPhysicalAllocator@@UAEXPAX@Z
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ?CBBBSoundPhysicalAllocator_FreeArgument_00a3f9a0@@YGXPAX@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3F9A0, 14 bytes. Name: Free is slot 2 of the base LHA::CAllocator in Ego_r.pdb and FableWin.pdb; the class is RTTI's.
// Retail bytes:  mov eax, dword ptr [esp + 4] ; push eax ; call 0xbfea14 ; pop ecx ; ret 4
#include "engine/CBBBSoundAllocator.h"
extern "C" void __cdecl free(void* block);   // MSVCR71 import thunk 0x00BFEA14

void CBBBSoundPhysicalAllocator::Free(void* block)
{
    free(block);
}

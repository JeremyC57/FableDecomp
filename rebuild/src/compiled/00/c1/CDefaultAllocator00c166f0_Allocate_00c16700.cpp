// CDefaultAllocator::Malloc(unsigned int size) -- slot 1: the C library's malloc
// Leaf: ?Malloc@CDefaultAllocator@@UAEPAXI@Z
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ?Allocate@CDefaultAllocator_00c166f0@@UAEPAXI@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C16700, 17 bytes.
// Name: the virtual functions of the base LHA::CAllocator are Malloc and Free in Ego_r.pdb and FableWin.pdb; the class name is descriptive.
// Callees: MSVCR71 malloc / free through the import table (0x01440158 / 0x01440154).
#include <stddef.h>
extern "C" __declspec(dllimport) void* __cdecl malloc(size_t size);
extern "C" __declspec(dllimport) void __cdecl free(void* block);
#include "libpk/CDefaultAllocator.h"

void* CDefaultAllocator::Malloc(unsigned int size)
{
    return malloc(size);
}

// CDefaultAllocator::Free(void* block) -- slot 2: the C library's free
// Leaf: ?Free@CDefaultAllocator@@UAEXPAX@Z
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ?Free@CDefaultAllocator_00c166f0@@UAEXPAX@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C16720, 15 bytes.
// Name: the virtual functions of the base LHA::CAllocator are Malloc and Free in Ego_r.pdb and FableWin.pdb; the class name is descriptive.
// Callees: MSVCR71 malloc / free through the import table (0x01440158 / 0x01440154).
#include <stddef.h>
extern "C" __declspec(dllimport) void* __cdecl malloc(size_t size);
extern "C" __declspec(dllimport) void __cdecl free(void* block);
#include "libpk/CDefaultAllocator.h"

void CDefaultAllocator::Free(void* block)
{
    free(block);
}

// CRegionSnapshot::~CRegionSnapshot() -- frees the twelve-byte region entry array at +0x8 through the array delete @ 0x00BFEB1C
// Leaf: ??1CRegionSnapshot@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C463A0, oracle length 11 bytes.
// Retail bytes:  mov eax, dword ptr [ecx + 8] ; push eax ; call 0xbfeb1c ; pop ecx ; ret
// Identity (descriptive, style): libpk has no PDB or RTTI; the CRegionSnapshot constructor 0x00C46400 allocates the array
//   and CGridCursor::UpdateRadius 0x00C37050 owns and destroys the snapshot. C32X s4ai: class from the shared
//   libpk/CGridCursor.h (was CClass_00c463a0::ReleaseMember_00c463a0).
void __cdecl operator delete[](void* p);   // 0x00BFEB1C (MSVCR71)
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursor.h"

CRegionSnapshot::~CRegionSnapshot()
{
    operator delete[](Entries);
}

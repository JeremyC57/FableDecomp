// public: void __thiscall CCriticalSectionLock::Lock(void)
// Leaf: ?Lock@CCriticalSectionLock@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A62980.
// Enters the wrapped critical section once (idempotent via a "locked" flag).
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32
#include "engine/CCriticalSectionLock.h"
#include "engine/Win32Types.h"           // EnterCriticalSection (kernel32 import, IAT 0x0143FE0C)
// Import (NF415, 2026-11-25): was `(*g_pfnEnter)(CriticalSection)` through an extern const pointer holding the baked IAT slot
//   0x0143FE0C; the slot is KERNEL32!EnterCriticalSection (Fable.exe import directory; reloc_bindings __imp__EnterCriticalSection@4
//   -> 0143fe0c; engine/Win32Types.h declares it). The pointer object g_pfnEnter (unread data, no table line) is gone.

void CCriticalSectionLock::Lock()
{
    if (!Locked)
    {
        EnterCriticalSection(&CriticalSection);
        Locked = 1;
    }
}

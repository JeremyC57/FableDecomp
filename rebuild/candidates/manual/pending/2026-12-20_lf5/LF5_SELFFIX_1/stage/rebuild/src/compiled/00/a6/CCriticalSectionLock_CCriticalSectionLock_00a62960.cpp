// CCriticalSectionLock::Release() -- leave the critical section if this guard still holds it, and mark it released
// Leaf: ?Release@CCriticalSectionLock@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A62960: `if (Locked) { LeaveCriticalSection(&CriticalSection) (IAT 0x0143FE10); Locked = false; }`.
// Name evidence: Ego_r.pdb 0x00C014F0 + FableWin.pdb 0x033B7230 ?Release@CCriticalSectionLock@@QAEXXZ; five landed callers (0x009C31E0,
//   0x009C4230, 0x009C5170, 0x009C5690, 0x009D6490) already bind this spelling at 0x00A62960. It wrongly defined the destructor
//   ??1CCriticalSectionLock@@QAE@XZ, which the real destructor 0x00A629A0 (header comment) also defines: group-1 collision. Same body
//   shape as the destructor, at its own address.
// Class: engine/CCriticalSectionLock.h (FABLE_RETAIL_CCRITICALSECTIONLOCK + _CRITICAL_SECTION_LOCK_METHODS_PASS32 declares Release), the
//   kernel32 import from engine/Win32Types.h.
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32
#include "engine/Win32Types.h"
#include "engine/CCriticalSectionLock.h"

void CCriticalSectionLock::Release()
{
    if (Locked) {
        LeaveCriticalSection(&CriticalSection);
        Locked = false;
    }
}

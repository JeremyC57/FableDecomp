// CCriticalSectionLock::CCriticalSectionLock(_RTL_CRITICAL_SECTION*, bool tryOnly) -- scoped lock: try-enter (Locked = success) or enter unconditionally (Locked = true)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A62920, length 54 bytes.
// Callees: KERNEL32 TryEnterCriticalSection (IAT 0x0143FD30), EnterCriticalSection (IAT 0x0143FE0C).
// Shape: the section pointer is stored and pushed before the branch (the push is common to both calls, so the
// compiler hoists it); `test eax,eax ; setne al ; mov [esi+4],al` is the bool conversion of the try result,
// the else arm stores an immediate 1. Both imports are called through their IAT slots (`__declspec(dllimport)`).
// Layout from engine/CCriticalSectionLock.h (PDB): CriticalSection +0, Locked +4.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/00a62920 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CCriticalSectionLock@@QAE@AAU_RTL_CRITICAL_SECTION@@_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#include "engine/CCriticalSectionLock.h"
extern "C" __declspec(dllimport) int __stdcall TryEnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
CCriticalSectionLock::CCriticalSectionLock(_RTL_CRITICAL_SECTION& section,bool tryOnly) : CriticalSection(section) {
    if (tryOnly) {
        Locked=TryEnterCriticalSection(&section)!=0;
    } else {
        EnterCriticalSection(&section);
        Locked=true;
    }
}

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

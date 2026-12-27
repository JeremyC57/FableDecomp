// Behaviour test for 0x00A62980 CCriticalSectionLock::Lock (NF415: linked): links the row object (the method is declared here, not
// defined). An unlocked lock enters its critical section through KERNEL32!EnterCriticalSection (the import the row calls) and sets the
// flag; a locked one does not enter again.
#include <cstdio>
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32
#include "engine/CCriticalSectionLock.h"
#include "engine/Win32Types.h"
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* section);
struct SLockImage { CRITICAL_SECTION* CriticalSection; bool Locked; };   // the lock's 8 bytes: a reference member and the flag

int main()
{
    static CRITICAL_SECTION cs;
    InitializeCriticalSection(&cs);
    SLockImage image; image.CriticalSection = &cs; image.Locked = false;
    CCriticalSectionLock& lock = *(CCriticalSectionLock*)&image;
    lock.Lock();                                        // the row (linked)
    bool ok = image.Locked == 1 && cs.RecursionCount == 1 && cs.OwningThread != 0;
    lock.Lock();                                        // already locked: no second enter
    ok = ok && image.Locked == 1 && cs.RecursionCount == 1;
    if (cs.RecursionCount > 0) LeaveCriticalSection(&cs);
    DeleteCriticalSection(&cs);
    std::printf(ok ? "LOCK_OK\n" : "LOCK_FAIL\n");
    return ok ? 0 : 1;
}

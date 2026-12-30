// CInstanceManager::GetCurrentInfo(long* position, long* loopCount, long* length) -- read the current instance's three info words (the position +0x174, the loop count +0x178, the length +0x170) and return 1; with no current instance store -1 / 0 / -1 and return whether a request is queued
// Leaf: ?GetCurrentInfo@CInstanceManager@@QAEHPAJ00@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2D420, length 112 bytes (102 + int3 padding), __fastcall, `ret 0Ch`, int.
// Caller: 0x00C15D93. Callees: GetCurrentInstance @ 0x00C2D2B0 (same TU, landed separately:
//   null while a request is queued, else &m_instances[m_current]), CInstance::GetPosition @ 0x00C38880, GetLength @ 0x00C38890,
//   GetLoopCount @ 0x00C38870.
// Identity: libpk's CInstanceManager (the file string `.\\CInstanceManager.cpp` of the landed Assign @ 0x00C2D5E0): two
//   0x180-byte instances at +0x18 (state word +0xF8; volume CRampedParam at +0x138, wrap flag +0x168), the current index
//   +0x318, a queued request +0x320 (0x1c bytes) with its flag +0x33c; the destructor @ 0x00C2D3B0 fades out with time 0
//   (0x00C2D210) and destroys the two instances through `eh vector destructor iterator` (element destructor 0x00C38B20).
//   No PDB covers libpk: the member and method names are descriptive.
// Shape: `this` stays in ecx across GetCurrentInstance because that body is in this TU (here a stand-in compiled first, out
//   of line) and leaves ecx alone; the out-pointer stores are in retail's order; `mov eax,1` / `xor eax,eax` (an int result),
//   the queued-request path falls into the found path's `return 1` (an `if (m_bPending) return 1; return 0;` pair becomes `setne`).
#define FABLE_RETAIL_CINSTANCEMANAGER_INSTANCES
#define FABLE_RETAIL_CINSTANCE_PLAYBACK
#include "libpk/CInstanceManager.h"

// Same-TU body of GetCurrentInstance (retail 0x00C2D2B0, landed separately); only GetCurrentInfo is graded from this file.
#pragma auto_inline(off)
CInstance* CInstanceManager::GetCurrentInstance()
{
    if (m_bPending)
        return 0;
    return &m_instances[m_current];
}
#pragma auto_inline(on)

int CInstanceManager::GetCurrentInfo(long* position, long* loopCount, long* length)
{
    CInstance* instance = GetCurrentInstance();
    if (!instance) {
        *length = -1;
        *position = -1;
        *loopCount = 0;
        if (!m_bPending)
            return 0;
    } else {
        *position = instance->GetPosition();
        *length = instance->GetLength();
        *loopCount = instance->GetLoopCount();
    }
    return 1;
}

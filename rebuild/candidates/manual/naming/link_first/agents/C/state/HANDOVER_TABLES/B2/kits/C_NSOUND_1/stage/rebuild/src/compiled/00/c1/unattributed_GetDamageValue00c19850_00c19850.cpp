// PKCEventTriggers::GetEntrySubEventCount(entry) -- under the module lock, the number of sub-events of an event
// Leaf: ?GetEntrySubEventCount@PKCEventTriggers@@QAEHPAVCNamedEntry@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C19850, 102 bytes, EH-framed; `ret 4`; `this` is not used. Called by slot 2 0x00C19B70.
// Descriptive: libpk has no PDB; the class is named after the interface LHA::CEventTriggers, the function after the slot that calls it.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?GetDamageValue@CDamageQuery_00c19850@@QAEJPAUCHero_00c19850@@@Z.
#include "libpk/PKCEventTriggers.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

int PKCEventTriggers::GetEntrySubEventCount(CNamedEntry* entry)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    return entry->GetList()->GetSubEventCount();
}

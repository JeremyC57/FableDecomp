// PKCEventTriggers::GetEntryDriver(entry, subEvent, variation) -- under the module lock, the driver of one variation of a sub-event, or 0 when one of the two is out of range
// Leaf: ?GetEntryDriver@PKCEventTriggers@@QAEPAUCDriver@@PAVCNamedEntry@@II@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C19760, 232 bytes, EH-framed; `ret 0Ch`; `this` is not used. Called by slot 1 0x00C19AD0. The list is asked for again before each use.
// Descriptive: libpk has no PDB; the class is named after the interface LHA::CEventTriggers, the function after the slot that calls it.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?QueryDamage@CHeroExperience_00c19760@@QAEJPAUIStats_00c19760@@KK@Z.
#include "libpk/PKCEventTriggers.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

CDriver* PKCEventTriggers::GetEntryDriver(CNamedEntry* entry, unsigned int subEvent, unsigned int variation)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (subEvent >= entry->GetList()->GetSubEventCount())
        return 0;
    if (variation >= entry->GetList()->GetVariationCount(subEvent))
        return 0;
    return entry->GetList()->GetDriver(subEvent, variation);
}

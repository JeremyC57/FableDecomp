// PKCEventTriggers::GetEntryVariationCount(entry, subEvent) -- under the module lock, the number of variations of a sub-event, or -1 when it is out of range
// Leaf: ?GetEntryVariationCount@PKCEventTriggers@@QAEHPAVCNamedEntry@@I@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C198C0, 166 bytes, EH-framed; `ret 8`; `this` is not used. Called by slot 3 0x00C19C10.
// Descriptive: libpk has no PDB; the class is named after the interface LHA::CEventTriggers, the function after the slot that calls it.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?QueryClampedValue_00c198c0@@YGJPAUCEntry_00c198c0@@K@Z.
#include "libpk/PKCEventTriggers.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

int PKCEventTriggers::GetEntryVariationCount(CNamedEntry* entry, unsigned int subEvent)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (subEvent >= entry->GetList()->GetSubEventCount())
        return -1;
    return entry->GetList()->GetVariationCount(subEvent);
}

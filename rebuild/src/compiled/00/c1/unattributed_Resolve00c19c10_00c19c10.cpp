// PKCEventTriggers::GetVariationCount(event, subEvent) -- slot 3: under the module lock, the number of variations of a sub-event, or -1 without the event
// Leaf: ?GetVariationCount@PKCEventTriggers@@UAEHABVCET@LHA@@I@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C19C10, 153 bytes, EH-framed; `ret 8`. Table (kit C_PKTABLES_4): the class is that of libpk/PKCEventTriggers.h, table 0x012B2F98; 0x00C198C0 gives the count.
// Descriptive: libpk has no PDB; the class is named after the interface LHA::CEventTriggers, whose record in both PDBs gives the name and the prototype of this slot.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?Resolve@CClothingSuitMap_00c19c10@@QAEJPAX0@Z.
#include "libpk/PKCEventTriggers.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

int PKCEventTriggers::GetVariationCount(const LHA::CET& event, unsigned int subEvent)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    CNamedEntry* entry = Find(event);
    if (!entry)
        return -1;
    return GetEntryVariationCount(entry, subEvent);
}

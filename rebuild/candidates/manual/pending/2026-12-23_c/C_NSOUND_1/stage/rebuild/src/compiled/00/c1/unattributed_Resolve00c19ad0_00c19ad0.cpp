// PKCEventTriggers::GetDriver(event, subEvent, variation) -- slot 1: under the module lock, the driver of one variation of a sub-event, or 0 without the event
// Leaf: ?GetDriver@PKCEventTriggers@@UAEPAVCDriver@LHA@@ABVCET@3@II@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C19AD0, 160 bytes, EH-framed; `ret 0Ch`. Table (kit C_PKTABLES_4): the class is that of libpk/PKCEventTriggers.h, table 0x012B2F98; 0x00C19760 gives the driver.
// Descriptive: libpk has no PDB; the class is named after the interface LHA::CEventTriggers, whose record in both PDBs gives the name and the prototype of this slot.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?Resolve@CClothingSuitMap_00c19ad0@@QAEJPAX00@Z.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CCustomDriver.h"
#include "libpk/PKCEventTriggers.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

LHA::CDriver* PKCEventTriggers::GetDriver(const LHA::CET& event, unsigned int subEvent, unsigned int variation)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    CNamedEntry* entry = Find(event);
    if (!entry)
        return 0;
    return GetEntryDriver(entry, subEvent, variation);
}

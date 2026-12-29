// PKCEventTriggers::GetRange(event) -- slot 4: under the module lock, the largest maximum distance of the drivers of an event, or -1 without the event
// Leaf: ?GetRange@PKCEventTriggers@@UAEMABVCET@LHA@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C199A0, 289 bytes, EH-framed; `ret 4`. Table (kit C_PKTABLES_4): the class is that of libpk/PKCEventTriggers.h, table 0x012B2F98; 0x00C1BA70 is CSoundPlayParameters::GetMaxDist.
//   The list and its counts are asked for again in every step, as in Fable.exe.
// Descriptive: libpk has no PDB; the class is named after the interface LHA::CEventTriggers, whose record in both PDBs gives the name and the prototype of this slot.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?GetMaxDamageInAnimation@CAnimationTable_00c199a0@@QAEMPAX@Z.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CCustomDriver.h"
#include "libpk/PKCEventTriggers.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

float PKCEventTriggers::GetRange(const LHA::CET& event)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    CNamedEntry* entry = Find(event);
    if (!entry)
        return -1.0f;
    float range = 0.0f;
    for (unsigned long subEvent = 0; subEvent < entry->GetList()->GetSubEventCount(); ++subEvent) {
        for (unsigned long variation = 0; variation < entry->GetList()->GetVariationCount(subEvent); ++variation) {
            CDriver* driver = entry->GetList()->GetDriver(subEvent, variation);
            if (driver->Params.GetMaxDist() > range)
                range = driver->Params.GetMaxDist();
        }
    }
    return range;
}

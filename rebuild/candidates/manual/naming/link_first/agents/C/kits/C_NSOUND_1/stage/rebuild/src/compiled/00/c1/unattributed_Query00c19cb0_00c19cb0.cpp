// PKCEventTriggers::GetTextEventTriggerCount(bank) -- slot 6: under the module lock, the number of text triggers of a bank
// Leaf: ?GetTextEventTriggerCount@PKCEventTriggers@@UAEHPAVCBank@LHA@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C19CB0, 109 bytes, EH-framed; `ret 4`. Table (kit C_PKTABLES_4): the class is that of libpk/PKCEventTriggers.h, table 0x012B2F98; the count is that of the bank's list by name.
// Descriptive: libpk has no PDB; the class is named after the interface LHA::CEventTriggers, whose record in both PDBs gives the name and the prototype of this slot.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?Query@CClothingSuitPartMap_00c19cb0@@QAEJPAX@Z.
#include "libpk/CItemList.h"
#include "libpk/PKCEventTriggers.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

int PKCEventTriggers::GetTextEventTriggerCount(LHA::CBank* bank)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    return GetScope(bank)->m_names.GetCount();
}

// PKCEventTriggers::GetEventTriggers(bank, callback) -- slot 5: under the module lock, calls the callback for each text trigger and each numeric trigger of a bank; 0
// Leaf: ?GetEventTriggers@PKCEventTriggers@@UAEHPAVCBank@LHA@@AAVCCallback@CEventTriggers@3@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C19D90, 170 bytes, EH-framed; `ret 8`. Table (kit C_PKTABLES_4): the class is that of libpk/PKCEventTriggers.h, table 0x012B2F98; the two visitors (0x012B2F88, 0x012B2F90)
//   are those of libpk/CEventTriggerVisitors.h; their inline destructors leave the store of the base table 0x012B260C.
// Descriptive: libpk has no PDB; the class is named after the interface LHA::CEventTriggers, whose record in both PDBs gives the name and the prototype of this slot.
#include "libpk/CItemList.h"
#include "libpk/CEventTriggerVisitors.h"
#include "libpk/PKCEventTriggers.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14

int PKCEventTriggers::GetEventTriggers(LHA::CBank* bank, LHA::CEventTriggers::CCallback& callback)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    CItemDispatcher* scope = GetScope(bank);
    CTextEventTriggerVisitor textVisitor(&callback);
    CNumericEventTriggerVisitor numericVisitor(&callback);
    scope->m_names.ForEach(&textVisitor);
    scope->m_items.ForEach(&numericVisitor);
    return 0;
}

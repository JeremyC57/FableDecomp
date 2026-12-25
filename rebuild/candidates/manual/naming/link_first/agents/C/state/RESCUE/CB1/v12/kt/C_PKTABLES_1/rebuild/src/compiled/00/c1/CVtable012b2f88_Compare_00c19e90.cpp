// CTextEventTriggerVisitor::Visit(CItem*) -- slot 0 of the class table 0x012B2F88: hands the hash and the text of an entry to LHA::CEventTriggers::CCallback::TextEventTrigger. Name descriptive.
// Leaf: ?Visit@CTextEventTriggerVisitor@@UAEXPAUCItem@@@Z
// Naming (R1, 2026-12-24): the self was ?Compare@CVtable_012b2f88@@UAEJPAUCUnprovenKeyPair_00c19e90@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C19E90, 43 bytes, thiscall, `ret 4`.
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CSTRING_COMPARE
#include "engine/CString.h"
#include "libpk/CItem.h"
#include "libpk/CEventTriggerVisitors.h"
void CTextEventTriggerVisitor::Visit(CItem* item)
{
    const char* text = item->GetName();
    m_pCallback->TextEventTrigger(item->GetHash(), text);
}

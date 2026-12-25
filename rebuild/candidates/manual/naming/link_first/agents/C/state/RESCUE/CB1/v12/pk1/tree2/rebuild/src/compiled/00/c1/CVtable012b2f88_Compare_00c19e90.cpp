// CTextEventTriggerVisitor::Visit(CItem*) -- slot 0 of the class table 0x012B2F88: hands the hash and the text of an entry to LHA::CEventTriggers::CCallback::TextEventTrigger. Name descriptive.
// Leaf: ?Visit@CTextEventTriggerVisitor@@UAEXPAUCItem@@@Z
// Naming (R1, 2026-12-24): the self was ?Visit@CTextEventTriggerVisitor@@UAEXPAUCItem@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C19E90, 43 bytes, thiscall, `ret 4`.
#include "libpk/CEventTriggerVisitors.h"
void CTextEventTriggerVisitor::Visit(CItem* item)
{
    CTextEventTriggerItem* trigger = reinterpret_cast<CTextEventTriggerItem*>(item);
    const char* text = *trigger->GetText();
    m_pCallback->TextEventTrigger(*trigger->GetHash(), text);
}

// CNumericEventTriggerVisitor::Visit(CItem*) -- slot 0 of the class table 0x012B2F90: hands the id of an entry to LHA::CEventTriggers::CCallback::NumericEventTrigger. Name descriptive.
// Leaf: ?Visit@CNumericEventTriggerVisitor@@UAEXPAUCItem@@@Z
// Naming (R1, 2026-12-24): the self was ?GetWorldMapNumber@@YIJPAVCMap@@PAXPAUP@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C19EE0.
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"
#include "libpk/CEventTriggerVisitors.h"
void CNumericEventTriggerVisitor::Visit(CItem* item)
{
    m_pCallback->NumericEventTrigger(item->GetKey());
}

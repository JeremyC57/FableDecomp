// CTextEventTriggerVisitor::~CTextEventTriggerVisitor() -- inline and empty: stores the vtable of CItemVisitor 0x012B260C; called by the deleting destructor 0x00C19F20. Name descriptive.
// Leaf: ??1CTextEventTriggerVisitor@@UAE@XZ
// Naming (R1, 2026-12-24): the self was ??1CTextEventTriggerVisitor@@UAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C19F00.
#include "libpk/CEventTriggerVisitors.h"
namespace {   // no retail function: makes VC7.1 write the inline destructor
void Destroy(CTextEventTriggerVisitor* visitor) { visitor->CTextEventTriggerVisitor::~CTextEventTriggerVisitor(); }
}

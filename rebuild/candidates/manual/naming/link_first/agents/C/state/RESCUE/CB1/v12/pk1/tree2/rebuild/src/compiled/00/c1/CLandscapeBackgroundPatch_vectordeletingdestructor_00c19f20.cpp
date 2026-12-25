// CTextEventTriggerVisitor deleting destructor -- slot 1 of the class table 0x012B2F88. Name descriptive.
// Leaf: ??_GCTextEventTriggerVisitor@@UAEPAXI@Z
// Naming (R1, 2026-12-24): the self was ??_GCTextEventTriggerVisitor@@UAEPAXI@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C19F20.
// Flags: /EHsc
#include "libpk/CEventTriggerVisitors.h"
namespace {   // no retail function: makes VC7.1 write the class table
CTextEventTriggerVisitor* Create() { return new CTextEventTriggerVisitor(0); }
}

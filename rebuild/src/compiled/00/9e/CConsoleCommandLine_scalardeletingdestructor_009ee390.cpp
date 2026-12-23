// CConsoleCommandLine::`scalar deleting destructor'(unsigned int) -- the string at +4, then ~CBaseClass, then delete on bit 0
// Leaf: ??_GCConsoleCommandLine@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EE390, 40 bytes, thiscall, `ret 4`. Slot 0 of ??_7CConsoleCommandLine 0x0129C400 (its only reference).
// Form: both PDBs flag the virtual destructor compiler-generated in the class record, and the body stores no vtable, so it is the implicit
//   destructor, expanded here. Was the free function CConsoleCommandLine_CompositeScalarDeletingDestructor(void*, int, unsigned int).
// Callees: ~CCharString 0x0099EAE0, ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_CTOR_BODIES
#include <new>
#include "engine/CConsoleCommandLine.h"

// Emission harness (owner 2026-12-19, compiler-generated destructors land in their implicit form); not a retail function.
namespace {   // Fidelity: scaffolding, not retail: makes this file emit the class table and with it the deleting destructor
void EmitTable(void* where, const CConsoleCommandLine& value) { new (where) CConsoleCommandLine(value); }
}

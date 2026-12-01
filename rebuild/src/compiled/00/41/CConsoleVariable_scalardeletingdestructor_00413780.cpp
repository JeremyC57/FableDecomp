// CConsoleVariable::`scalar deleting destructor'(unsigned int flags) -- compiler-generated: the implicit destructor (only the inline base destructor is left: the CConsoleInputBase vtable, then the Name string), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCConsoleVariable@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00413780, 39 bytes (+ int3 padding), thiscall, `ret 4`; the bytes of 0x00413480 with its own
//   call displacements. Slot 0 of vtable 0x0122E5C8 (RTTI .?AVCConsoleVariable@@ : CConsoleInputBase).
// Identity: the class's own deleting destructor (vtable slot 0): FableWin.pdb ??_GCConsoleVariable@@UAEPAXI@Z (one PDB set). The destructor is
//   implicit here; the store is the BASE vtable ??_7CConsoleInputBase@@6B@ 0x0122E5B0 (Ego_d name set): the derived store is dead and dropped.
// wfb1 / wfh4 (2026-12-01): was a free __fastcall stand-in on a row-local model that typed the vtable address as a number (purity grade
//   baked_address). Now the class of the new engine/CConsoleVariable.h on engine/CConsoleCommandBase.h's polymorphic CConsoleInputBase.
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLEINPUTBASE_INLINE_DTOR
#include "engine/CGenericVar.h"
#include "engine/CConsoleVariable.h"

namespace {
// Fidelity: scaffolding, not retail: the smallest construction of the class, so this TU emits CConsoleVariable's vtable and with it the scalar
// deleting destructor (both pick-any COMDATs). An explicit call of the implicit destructor alone emits neither (the derived vtable store is dead
// there too). Internal to this TU.
CConsoleVariable* ReferenceConsoleVariableVtable()
{
    return new CConsoleVariable;
}
}

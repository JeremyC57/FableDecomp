// CConsoleCommandBase::`scalar deleting destructor'(unsigned int) -- free the parameter-type vector, unwind CConsoleInputBase (its vtable, the Name string), flag-tested delete
// Leaf: ??_GCConsoleCommandBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00414FC0, 61 bytes, thiscall, `ret 4`.
// Identity: slot 0 of the CConsoleCommandBase vtable 0x0122E638 (rtti-vtables.tsv); the second vptr store 0x0122E5B0 is
//   CConsoleInputBase's. The catalog label CWaterPatchMesh::`scalar_deleting_destructor' is propagated. It sits right
//   after the landed out-of-line ~CConsoleCommandBase 0x00414F90 (same TU), whose body it inlines.
// Callees: free 0x00BFEA14 (ParamTypes is an STLport vector<EGenericVarType> over the malloc allocator),
//   ~CCharString 0x0099EAE0 (Name, +0x04), operator delete 0x00BFE9BC.
// Shape: both destructors are written in their class with an empty body (engine/CConsoleCommandBase.h), and this function expands them; the deleting destructors of the derived
//   commands call the out-of-line copy 0x00414F90. HEAD defined ~CConsoleCommandBase here as a strong function, which clashes with the pick-any copies of the other units.
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLEINPUTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCONSOLECOMMANDBASE_INLINE_DTOR
#define FABLE_RETAIL_CCONSOLECOMMAND
#include "engine/CConsoleCommandBase.h"

namespace {
// Fidelity: scaffolding, not retail (as in the landed 0x00413780): the smallest construction of the class, so this file emits its class table and
// with it this function (pick-any COMDATs). Internal to this file.
CConsoleCommandBase* ReferenceConsoleCommandVtable()
{
    return new CConsoleCommand<CConsole>;
}
}

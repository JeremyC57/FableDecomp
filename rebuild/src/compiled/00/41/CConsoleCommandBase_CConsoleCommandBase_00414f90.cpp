// CConsoleCommandBase::~CConsoleCommandBase() -- free the parameter-type vector, then unwind CConsoleInputBase (its Name string)
// Leaf: ??1CConsoleCommandBase@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00414F90, 40 bytes.
// The first vptr store is 0x0122E638, the RTTI class table of CConsoleCommandBase; the second, 0x0122E5B0, is CConsoleInputBase's: both destructors are written in the
// class with an empty body. Then the implicit work: free (0x00BFEA14) of ParamTypes (+0x08), and a tail jump to ~CCharString (0x0099EAE0) on Name (+0x04).
// The body is inline in the class: the deleting destructor 0x00414FC0 expands it, the deleting destructors of the derived commands (0x00415050, 0x006BBEE0, 0x009EFFF0)
// call this copy. So the row emits it as retail did, as a pick-any copy.
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLEINPUTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCONSOLECOMMANDBASE_INLINE_DTOR
#define FABLE_RETAIL_CCONSOLECOMMAND
#include "engine/CConsoleCommandBase.h"

namespace {
// Fidelity: scaffolding, not retail (as in the landed 0x00413780): the smallest construction of the class, so this file emits its class table and
// with it this destructor (pick-any COMDATs). Internal to this file.
CConsoleCommandBase* ReferenceConsoleCommandVtable()
{
    return new CConsoleCommand<CConsole>;
}
}

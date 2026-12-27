// CConsoleCommandBase::CConsoleCommandBase(const CCharString&, const EGenericVarType&) -- a console command with a name and one parameter
// Leaf: ??0CConsoleCommandBase@@QAE@ABVCCharString@@ABW4EGenericVarType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00414F30, 49 bytes. Callers: 0x009ED190 (four times) and the constructor of CConsoleCommand<CConsole> 0x009F0010.
// Name: FableWin.pdb and Ego_d.pdb; the class record of Ego_r.pdb has the function too.
// Callees: CCharString's copy constructor 0x0099EC30, CConsoleCommandParameters' constructor for one type 0x009EBB30.
// Class tables: 0x0122E5B0 (CConsoleInputBase), then 0x0122E638 (CConsoleCommandBase).
// The body stands in the class (engine/CConsoleCommandBase.h): Fable.exe expands it in CGameTimeManager's constructor 0x006BBC30 and calls it in 0x009ED190. So the
//   row emits it as a pick-any copy, like the landed 0x006BBC30.
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLEINPUTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCONSOLECOMMANDBASE_INLINE_DTOR
#define FABLE_RETAIL_CCONSOLECOMMAND
#define FABLE_RETAIL_CCONSOLECOMMAND_CTORS
#include "engine/CConsoleCommandBase.h"

namespace {
// Fidelity: scaffolding, not retail (as in the landed 0x00414F90, 0x00414FC0 and 0x009EFFF0): the construction of a derived command, which
// uses the constructor of the row. The class table and the deleting destructor 0x00414FC0 come with it. Internal to this file.
CConsoleCommandBase* ReferenceConsoleCommandVtable(const CCharString& name, CConsole& console, CConsoleCommand<CConsole>::TFunction function, const EGenericVarType& type)
{
    return new CConsoleCommand<CConsole>(name, console, function, type);
}
}

// CConsoleVariable::GetTypeAsString() const -- the console entry's type name, "variable"
// Leaf: ?GetTypeAsString@CConsoleVariable@@EBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00413700, 25 bytes, thiscall, `ret 4` (hidden result pointer):
//   `push esi ; mov esi,[esp+8] ; push -1 ; push offset "variable" ; mov ecx,esi ; call CCharString::CCharString(const char*, long) 0x0099EBF0 ;
//   mov eax,esi ; pop esi ; ret 4`. `this` is unused.
// Identity: slot 3 of vtable 0x0122E5C8 (RTTI .?AVCConsoleVariable@@); Ego_r.pdb + FableWin.pdb
//   ?GetTypeAsString@CConsoleVariable@@EBE?AVCCharString@@XZ (private virtual const).
// wfh4 (2026-12-01): was a non-virtual, non-const member of a row-local stand-in class CConsoleVariable_Methods. Now the override declared by
//   the new engine/CConsoleVariable.h (FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29: the polymorphic CConsoleInputBase).
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#include "engine/CGenericVar.h"
#include "engine/CConsoleVariable.h"

CCharString CConsoleVariable::GetTypeAsString() const
{
    return CCharString("variable", -1);
}

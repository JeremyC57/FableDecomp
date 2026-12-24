// CConsoleCommandParameters::AddParameterType(const EGenericVarType&) -- appends one parameter type to a console command's list
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EBD90, 50 bytes, thiscall `ret 4`.
// Leaf: ?AddParameterType@CConsoleCommandParameters@@QAEXABW4EGenericVarType@@@Z
// Identity: Ego_r.pdb and FableWin.pdb both have AddParameterType directly after the four constructors of the class, as retail has it after
//   0x009EBB30, 0x009EBB80, 0x009EBC00 and 0x009EBCB0.
// Retail bytes:  mov eax,[ecx+4] ; cmp eax,[ecx+8] ; je G ; test eax,eax ; je S ; mov edx,[esp+4] ; mov edx,[edx] ; mov [eax],edx ; S: add dword ptr [ecx+4],4 ; ret 4 ; G: push 1 ; push 1 ; lea edx,[esp+0Ch] ; push edx ; mov edx,[esp+10h] ; push edx ; push eax ; call InsertGrow ; ret 4
// Shape: std::vector<EGenericVarType>::push_back on the only member: with spare capacity the value is constructed at _M_finish (hence the null
//   test), else _M_insert_overflow 0x009EF900 is called for one element at the end.
// Option S: one unit with 0x009EBB30, whose file defines the four constructors and AddParameterType.
#include "../src/compiled/00/9e/CConsoleCommandParameters_CConsoleCommandParameters_009ebb30.cpp"

// CScriptBase::`scalar deleting destructor'(unsigned int flags) -- the destructor (expanded), then free the object when bit 0 is set
// Leaf: ??_GCScriptBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CBD4F0, 30 bytes, thiscall, `ret 4`; calls 00cbd510=CScriptBase::~CScriptBase ; 00bfe9bc=MSVCR71.DLL::operator_delete.
// Naming wave 33 (family ctorB): slot 0 of vtable 0x012C1648 (no RTTI), the vtable the landed constructor 0x00CB8110 stores last
//   (??0CScriptBase@@QAE@XZ, Ego_r.pdb / FableWin.pdb); FableWin.pdb ??_GCScriptBase@@UAEPAXI@Z; Ego_r.pdb ??1CScriptBase@@UAE@XZ; FableWin.pdb ??1CScriptBase@@UAE@XZ.
//   Was a free __fastcall stand-in (catalog CVtable_012c1648::`scalar deleting destructor').
// Shape: the compiler writes the deleting destructor beside the class table, in the file with the constructor: the landed row 0x00CB8110,
//   included below with no code of its own (Option S: one retail compiland).
#include "../src/compiled/00/cb/CScriptBase_CScriptBase_00cb8110.cpp"

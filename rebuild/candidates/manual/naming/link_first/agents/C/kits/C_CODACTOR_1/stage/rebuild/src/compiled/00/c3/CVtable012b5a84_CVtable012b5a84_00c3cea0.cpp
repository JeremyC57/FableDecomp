// CCodaEnvironment::CCodaEnvironment() -- the base constructor, then the class table, then no reverb (+0x7C)
// Leaf: ??0CCodaEnvironment@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3CEA0, 25 bytes, thiscall. Callee: CCodaObject::CCodaObject 0x00C4CF20; stores the class table 0x012B5A84.
// Identity: CCodaContext::Create 0x00C3DFD0 passes it on (0x00C3E1F5) for its array of environments; the destructor 0x00C3CEC0 stores the same table.
//   GameCODA 2.10 CODAApi.lib defines the symbol in CodaContext.obj with the same length and the same two references.
// Thin row of CCodaContext::CreateEnvironment 0x00C3DDE0, whose file emits the constructor and the whole class table.
// Naming (kit C_CODACTOR_1): the self was ??0CVtable_012b5a84@@QAE@XZ.
#include "../src/compiled/00/c3/CAudioSystem_CreateListenerState_00c3dde0.cpp"

// CCoda3DSource::CCoda3DSource() -- the base constructor, then the class table; the class adds nothing of its own
// Leaf: ??0CCoda3DSource@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3D970, 18 bytes, thiscall. Callee: CCodaSource::CCodaSource 0x00C42D60; stores the class table 0x012B5AB0.
// Identity: CCodaContext::Create 0x00C3DFD0 passes it on (0x00C3E109) for its array of 3D sources, beside the vector deleting destructor's class CCoda3DSource 0x00C3D910.
//   GameCODA 2.10 CODAApi.lib defines the symbol in CodaContext.obj with the same length and the same two references.
// Thin row of CCodaContext::Create3DSource 0x00C3DB80, whose file emits the constructor and the whole class table.
// Naming (kit C_CODACTOR_1): the self was ??0C3DAnimationUtil@@QAE@XZ.
#include "../src/compiled/00/c3/CCodaContext_Create3DSource_00c3db80.cpp"

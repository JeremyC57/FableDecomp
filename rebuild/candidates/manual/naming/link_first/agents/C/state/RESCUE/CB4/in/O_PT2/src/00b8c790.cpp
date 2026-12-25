// CEngineBillboardGenerator::`vector deleting destructor'(unsigned int) `adjustor{4}' -- CEngineComponent-subobject vtable entry: this -= 0x4, jump to the deleting destructor 0x00B8C7A0
// Leaf: ??_ECEngineBillboardGenerator@@W3AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B8C790, 3+5 bytes: `sub ecx,0x4 ; jmp 0x00B8C7A0`. Compiler-generated adjustor thunk.
// Identity (two sources): (1) slot 0 of the CEngineComponent (+4) vtable 0x012A3BFC (RTTI complete-object locator offset 0x4, class
//   .?AVCEngineBillboardGenerator@@; the catalog's "vfunc_0"); (2) its jump target 0x00B8C7A0 is slot 0 of the primary vtable 0x012A3BF4, the class's
//   ??_G. VC7.1 names the slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the adjustor in the
//   thunk name (??_ECEngineBillboardGenerator@@W3AEPAXI@Z); objdump -t of this object shows the leaf.
// Callees: ??_GCEngineBillboardGenerator@@UAEPAXI@Z 0x00B8C7A0 (bound as its ??_E alias).
// Option S thin row: the row of the constructor 0x00B8B630, ??0CEngineBillboardGenerator@@QAE@XZ, stores the class's tables, so VC7.1 makes this function there
//   as a pick-any COMDAT, with retail's bytes; it is included below with no code of its own. The row defined that function a second time before,
//   only to make the compiler write the tables.
#include "../src/compiled/00/b8/CEngineBillboardGenerator_CEngineBillboardGenerator_00b8b630.cpp"

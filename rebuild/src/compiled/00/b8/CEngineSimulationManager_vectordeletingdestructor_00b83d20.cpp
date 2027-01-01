// CEngineSimulationManager::`vector deleting destructor'(unsigned int) `adjustor{4}' -- CEngineComponent-subobject vtable entry: this -= 0x4, jump to the deleting destructor 0x00B83FA0
// Leaf: ??_ECEngineSimulationManager@@W3AEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B83D20, 3+5 bytes: `sub ecx,0x4 ; jmp 0x00B83FA0`. Compiler-generated adjustor thunk.
// Identity (two sources): (1) slot 0 of the CEngineComponent (+4) vtable 0x012A394C (RTTI complete-object locator offset 0x4, class
//   .?AVCEngineSimulationManager@@; the catalog's "vfunc_0"); (2) its jump target 0x00B83FA0 is slot 0 of the primary vtable 0x012A3954, the class's
//   ??_G. VC7.1 names the slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the adjustor in the
//   thunk name (??_ECEngineSimulationManager@@W3AEPAXI@Z); objdump -t of this object shows the leaf.
// Callees: ??_GCEngineSimulationManager@@UAEPAXI@Z 0x00B83FA0 (bound as its ??_E alias).
// Option S thin row: the unit is the row of the destructor 0x00B81CF0, which writes the class tables and this thunk.
#include "../src/compiled/00/b8/CEngineSimulationManager_CEngineSimulationManager_00b81cf0.cpp"

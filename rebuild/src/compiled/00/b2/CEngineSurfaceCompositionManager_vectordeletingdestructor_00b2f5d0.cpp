// CEngineSurfaceCompositionManager::`vector deleting destructor'(unsigned int) `adjustor{124}' -- CEngineComponent-subobject vtable entry: this -= 0x7c, jump to the deleting destructor 0x00B2F6E0
// Leaf: ??_ECEngineSurfaceCompositionManager@@WHM@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2F5D0, 3+5 bytes: `sub ecx,0x7c ; jmp 0x00B2F6E0`. Compiler-generated adjustor thunk.
// Identity (two sources): (1) slot 0 of the CEngineComponent (+0x7C) vtable 0x012A1200 (RTTI complete-object locator offset 0x7c, class
//   .?AVCEngineSurfaceCompositionManager@@; the catalog's "vfunc_0"); (2) its jump target 0x00B2F6E0 is slot 0 of the primary vtable 0x012A1208, the class's
//   ??_G. VC7.1 names the slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the adjustor in the
//   thunk name (??_ECEngineSurfaceCompositionManager@@WHM@AEPAXI@Z); objdump -t of this object shows the leaf.
// Source: the thunk is written with the table, in every unit that defines the class's constructor or destructor. The unit 0x00B2D1B0 (the destructor) is included below
//   with no code of its own; before, this file held a second text of it.
// Callee: ??_GCEngineSurfaceCompositionManager@@UAEPAXI@Z 0x00B2F6E0 (bound as its ??_E alias).
#include "../src/compiled/00/b2/CEngineSurfaceCompositionManager_CEngineSurfaceCompositionManager_00b2d1b0.cpp"

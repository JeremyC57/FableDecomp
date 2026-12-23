// CEnginePrimitiveAttachmentManager::`vector deleting destructor'(unsigned int) `adjustor{4}' -- CEngineComponent-subobject vtable entry: this -= 0x4, jump to the deleting destructor 0x00B3ADC0
// Leaf: ??_ECEnginePrimitiveAttachmentManager@@W3AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B3AAD0, 3+5 bytes: `sub ecx,0x4 ; jmp 0x00B3ADC0`. Compiler-generated adjustor thunk.
// Identity (two sources): (1) slot 0 of the CEngineComponent (+4) vtable 0x012A1A78 (RTTI complete-object locator offset 0x4, class
//   .?AVCEnginePrimitiveAttachmentManager@@; the catalog's "vfunc_0"); (2) its jump target 0x00B3ADC0 is slot 0 of the primary vtable 0x012A1AB0, the class's
//   ??_G. VC7.1 names the slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the adjustor in the
//   thunk name (??_ECEnginePrimitiveAttachmentManager@@W3AEPAXI@Z); objdump -t of this object shows the leaf.
// Callees: ??_GCEnginePrimitiveAttachmentManager@@UAEPAXI@Z 0x00B3ADC0 (bound as its ??_E alias).
// Option S thin row: the row of the destructor 0x00B39F70, ??1CEnginePrimitiveAttachmentManager@@UAE@XZ, stores the class's tables, so VC7.1 makes this function there
//   as a pick-any COMDAT, with retail's bytes; it is included below with no code of its own. The row defined that function a second time before,
//   only to make the compiler write the tables.
#include "../src/compiled/00/b3/CEnginePrimitiveAttachmentManager_CEnginePrimitiveAttachmentManager_00b39f70.cpp"

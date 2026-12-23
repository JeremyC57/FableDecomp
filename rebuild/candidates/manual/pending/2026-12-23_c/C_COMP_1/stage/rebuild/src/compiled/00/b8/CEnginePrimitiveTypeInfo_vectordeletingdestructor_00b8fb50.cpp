// CEnginePrimitiveTypeInfo::`vector deleting destructor'(unsigned int) `adjustor{12}' -- CBaseClassNonCopyable-subobject vtable entry: this -= 0xc, jump to the deleting destructor 0x00B8FB60
// Leaf: ??_ECEnginePrimitiveTypeInfo@@WM@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B8FB50, 3+5 bytes: `sub ecx,0xc ; jmp 0x00B8FB60`. Compiler-generated adjustor thunk.
// Identity (two sources): (1) slot 0 of the CBaseClassNonCopyable (+0xC) vtable 0x012A3D4C (RTTI complete-object locator offset 0xc, class
//   .?AVCEnginePrimitiveTypeInfo@@; the catalog's "vfunc_0"); (2) its jump target 0x00B8FB60 is slot 0 of the primary vtable 0x012A3D14, the class's
//   ??_G. VC7.1 names the slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the adjustor in the
//   thunk name (??_ECEnginePrimitiveTypeInfo@@WM@AEPAXI@Z); objdump -t of this object shows the leaf.
// Callees: ??_GCEnginePrimitiveTypeInfo@@UAEPAXI@Z 0x00B8FB60 (bound as its ??_E alias).
// Option S thin row: the row of the constructor 0x00B8FAA0, ??0CEnginePrimitiveTypeInfo@@QAE@XZ, stores the class's tables, so VC7.1 makes this function there
//   as a pick-any COMDAT, with retail's bytes; it is included below with no code of its own. The row defined that function a second time before,
//   only to make the compiler write the tables.
#include "../src/compiled/00/b8/CEnginePrimitiveTypeInfo_CEnginePrimitiveTypeInfo_00b8faa0.cpp"

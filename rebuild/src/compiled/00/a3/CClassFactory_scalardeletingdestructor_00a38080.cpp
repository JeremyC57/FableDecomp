// CClassFactory::`scalar deleting destructor'(unsigned int flags) -- destroy the class list and the class-type table, run the CBaseClassNonCopyable destructor, free when flags & 1
// Leaf: ??_GCClassFactory@@MAEPAXI@Z
// Naming (naming wave 24): ~CBaseClassNonCopyable 0x0099A300 is protected virtual (Ego_r.pdb / FableWin.pdb ??1CBaseClassNonCopyable@@MAE@XZ, engine/CBaseClassNonCopyable.h).
// Retail: Fable.exe @ 0x00A38080, 78 bytes (+ int3 padding), thiscall `ret 4`. Slot 0 of the CClassFactory vtable
//   0x0129CF70 (rtti-vtables.tsv; the only reference to the function).
// Callees: list<CClass*>::~list 0x00A376A0, __destroy_aux<CClassTypeInfo*> 0x00A37AF0, free 0x00BFEA14, ~CBaseClassNonCopyable 0x0099A300, operator delete 0x00BFE9BC.
// Label: catalog "CGuiControlTreePane_Destructor" is a fold label.
// Layout: as the landed constructor 0x00A373B0 (FableWin.pdb names at the retail offsets): ClassTypeInfo +0x04 (12-byte
//   STLport vector), MaxClassTypeID +0x10, NoAllocatedClasses +0x14, ClassList +0x18 (4-byte STLport list).
// Shape: a user-declared empty virtual destructor DEFINED OUT OF LINE in this TU re-stores the vtable first and is
//   inlined into the vtable's `??_G` (an in-class `{ }` definition left every member destructor out of line there); members die in reverse order
//   (ClassList through its out-of-line destructor, then the vector: _Destroy over [start, finish) and the
//   null-tested free of the block), then the base destructor, then the flags test and operator delete.
// B_HOTNAMES_2 (2026-12-23): the destructor is in the file of 0x00A37360, whose object holds this function too; the row is that file. Bytes unchanged.
#include "../src/compiled/00/a3/CClassFactory_CClassFactory_00a37360.cpp"

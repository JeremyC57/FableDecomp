// CEnvironmentThemeDaySetDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit ~CEnvironmentThemeDaySetDef expanded (the TimeTheme array's out-of-line destructor, then the out-of-line ~CParentDefClassBase 0x00430300), then operator delete when bit 0 of the flags is set
// Leaf: ??_GCEnvironmentThemeDaySetDef@@UAEPAXI@Z
// Retail: Fable.exe @ 0x00455C64 (size-optimised def TU: `pop ecx` after the delete). Identity: slot 0 of vtable 0x0123360C, RTTI
//   .?AVCEnvironmentThemeDaySetDef@@ (the catalog name agrees); it follows the constructor 0x00455C43 in the same TU.
// Callees: the TimeTheme destructor 0x0045359E (CArray<CEnvironmentThemeDef>, the vector's out-of-line COMDAT), CParentDefClassBase::
//   ~CParentDefClassBase 0x00430300 (Ego_r.pdb / FableWin.pdb ??1CParentDefClassBase@@UAE@XZ), operator delete 0x00BFE9BC.
// Unit: thin row of 0x0045C0E1, CEnvironmentThemeDaySetDef::Alloc: VC7.1 writes this function there, with the constructor that Alloc calls.
#include "../src/compiled/00/45/CEnvironmentThemeDaySetDef_Alloc_0045c0e1.cpp"

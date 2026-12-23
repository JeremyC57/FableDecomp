// CStaticMapBankFile::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the base's destructor (CStaticMapBankFile
//   has none of its own), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCStaticMapBankFile@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B43320, 30 bytes, thiscall, `ret 4`; vftable 0x012A1EE4 slot 0 and nowhere else.
// Identity: retail RTTI .?AVCStaticMapBankFile@@ of the vftable; the class is in Ego_r.pdb and FableWin.pdb, its destructor is compiler-made in both (compgen=1).
//   It calls CBankFileAsync::~CBankFileAsync 0x009D6490. Was ?ScalarDeletingDestructor@CStaticMapBankFile@@QAEPAXI@Z.
// TU: VC7.1 emits ??_GCStaticMapBankFile@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr. The unit of CEngineWorldMap's
//   constructor 0x00B423F0 defines the class's constructor 0x00B3ECC0, which stores it; it is included below with no code of its own (thin row).
#include "../src/compiled/00/b4/CEngineWorldMap_CEngineWorldMap_00b423f0.cpp"

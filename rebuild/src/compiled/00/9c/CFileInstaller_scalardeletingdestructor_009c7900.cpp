// CFileInstaller::`scalar deleting destructor'(unsigned int flags) -- calls the destructor, frees the object when bit 0 of flags is set, returns this
// Leaf: ??_GCFileInstaller@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C7900, 30 bytes, thiscall `ret 4`; slot 0 of CFileInstaller's vftable.
// Name: Ego_r.pdb + FableWin.pdb ??_GCFileInstaller@@UAEPAXI@Z. Callees: CFileInstaller::~CFileInstaller 0x009C5170, operator delete 0x00BFE9BC.
// Respell (C32X, 2026-12-11): was the free stand-in ?ScalarDeletingDestructor@CFileInstaller@@QAEPAXI@Z over a row-local class model (a
//   `Dtor()` binding). VC7.1 emits the ??_G as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr: the constructor
//   0x009C5890 and the destructor 0x009C5170 (both landed, same TU in retail; both objects emit this copy, same bytes). This function is
//   produced by that translation unit, included below with no code of its own (the 0x00838740 CThingNoise thin-row pattern).
#include "../src/compiled/00/9c/CFileInstaller_CFileInstaller_009c5890.cpp"

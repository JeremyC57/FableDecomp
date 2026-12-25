// NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh::`scalar deleting destructor'(unsigned int flags) -- the compiler's own function of the class: the destructor in line, then operator delete when bit 0 of flags is set
// Leaf: ??_GCTCGraphicAppearanceAnimatedMesh@NGraphicAppearance@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077B6B0, 80 bytes, thiscall, `ret 4`; slot 0 of the class table 0x0126ACDC.
// Name: Ego_r.pdb and FableWin.pdb. Callees: CTCGraphicAppearance::UnregisterComponent 0x004C0000, ~CTCBase 0x00686830, operator delete 0x00BFE9BC.
// TU: VC7.1 emits the function as a pick-any COMDAT beside the class table. The file of the constructor 0x0077B250 stores the table and defines the destructor; that file is included with no code of its own.
#include "../src/compiled/00/77/NGraphicAppearanceCTCGraphicAppearanceAnimatedMesh_CTCGraphicAppearanceAnimatedMesh_0077b250.cpp"

// CBaseClassNonCopyable::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is empty and inline here
// Leaf: ??_GCBaseClassNonCopyable@@MAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099A470, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x0129A7C4, RTTI .?AVCBaseClassNonCopyable@@, the only RTTI class table that points here; the spelling is in FableWin.pdb.
//   RTTI bases: .?AVCBaseClass@@.
// Shape: only CBaseClass has a destructor body (inline, empty), so the one vftable store left is the root's, 0x01231710; then the flag test and operator delete 0x00BFE9BC.
// Naming (GEN5, 2026-12-22, kit GEN_NONCOPY_1): the self was ??_GCBaseClass@@UAEPAXI@Z, the name of the root class whose vftable the body stores.
// Name: Ego_r.pdb has ??_ECBaseClassNonCopyable@@MAEPAXI@Z, FableWin.pdb both; `M` because the destructor is protected (engine/CBaseClassNonCopyable.h).
// TU: the constructor's unit (0x0099A2F0, same run of retail code) stores the vftable, so it emits this pick-any COMDAT; the unit is included with no code of its own (Option S).
#include "../src/compiled/00/99/CBaseClassNonCopyable_CBaseClassNonCopyable_0099a2f0.cpp"

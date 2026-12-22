// CCachedFile::`scalar deleting destructor'(unsigned int flags) -- calls ~CCachedFile 0x00826380, then frees this when bit 0 of flags is set; returns this
// Leaf: ??_GCCachedFile@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00826420, 30 bytes, thiscall, `ret 4`.
// Identity: slot 0 of the CCachedFile vtable 0x012724D4; its calls go to ~CCachedFile 0x00826380 and operator delete 0x00BFE9BC. Ego_r.pdb and FableWin.pdb both list
//   ??_GCCachedFile@@UAEPAXI@Z. Was the stand-in ?ScalarDeletingDestructor@CCachedFile@@QAEPAXI@Z over a row-local class.
// TU: VC7.1 emits this function as a pick-any COMDAT in the landed row 0x00826380 (CCachedFile_CCachedFile_00826380.cpp), whose unit defines the virtual destructor
//   and so emits the vtable. That row is not edited. Included below with no code of its own (Option S: one retail compiland).
#include "../src/compiled/00/82/CCachedFile_CCachedFile_00826380.cpp"

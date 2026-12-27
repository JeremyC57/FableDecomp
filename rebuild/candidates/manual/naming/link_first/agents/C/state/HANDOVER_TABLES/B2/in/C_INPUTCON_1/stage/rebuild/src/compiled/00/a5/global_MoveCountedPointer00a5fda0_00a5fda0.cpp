// std::__copy for CCountedPointer<CJoystick> -- assigns the pointers of a range one by one and returns the end of the copy
// Leaf: ??$__copy@PAV?$CCountedPointer@VCJoystick@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCJoystick@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5FDA0, 115 bytes.
// Unit: include-only row (Option S) of 0x00A5FFD0, which calls it to empty the list of joysticks.
// Name: STLport 4.6 (_algobase.h) and VC7.1's spelling of it for this element, as in the landed rows of the other elements (0x00A2B340, 0x00A95C00). The PDB builds use
//   another STL and do not have it.
// Callee: operator delete 0x00BFE9BC.
#include "../src/compiled/00/a5/CInputManagerDX_CInputManagerDX_00a5ffd0.cpp"

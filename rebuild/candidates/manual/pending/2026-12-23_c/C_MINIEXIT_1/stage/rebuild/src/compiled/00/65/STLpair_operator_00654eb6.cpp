// std::pair<C3DVector, CCharString>::operator=(const pair&) -- the compiler's own assignment: the vector as a block, then the string's operator=
// Leaf: ??4?$pair@VC3DVector@@VCCharString@@@std@@QAEAAU01@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00654EB6, 36 bytes, thiscall, `ret 4`, compiled for size; one call, at 0x0065583C in __copy 0x00655828. Callee: CCharString::operator= 0x0099EFB0.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Thin row of 0x00655828 std::__copy: the file holds the copy.
#include "../src/compiled/00/65/std_copy_00655828.cpp"

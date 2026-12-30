// CArray<unsigned short>::push_back(const unsigned short&) -- appends one number, growing the array when it is full
// Flags: /O2 /Oy
// Leaf: ?push_back@?$CArray@G@@QAEXABG@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009B4A20, 52 bytes, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Callers: 0x00A868C0 and 0x00F3D980.
// Form: explicit instantiation of the shared header's body, which expands std::vector<unsigned short>::push_back.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY_PUSHBACK
#include "engine/CArray.h"
template void CArray<unsigned short>::push_back(const unsigned short&);

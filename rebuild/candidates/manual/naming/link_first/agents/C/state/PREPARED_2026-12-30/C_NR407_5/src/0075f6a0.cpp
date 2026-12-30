// CArray<C3DVector>::CArray(const CArray<C3DVector>& other) -- copies the points with the copy constructor of std::vector<C3DVector>
// Leaf: ??0?$CArray@VC3DVector@@@@QAE@ABV0@@Z
// Flags: /O2 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075F6A0, 19 bytes, `ret 4`; nothing in Fable.exe refers to it.
// Callee: std::vector<C3DVector> copy constructor 0x006F0810.
// TU: Option S thin row of 0x0075DDF0 (CTCCameraPointScriptedSpline::UpdateSplines), whose object writes this copy; no code of its own here.
#include "../src/compiled/00/75/CTCCameraPointScriptedSpline_UpdateSplines_0075ddf0.cpp"

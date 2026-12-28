// NShape::CSubdivisionTriangle::CSubdivisionTriangle(owner, points) -- a closed shape over these points; then its up direction is worked out
// Leaf: ??0CSubdivisionTriangle@NShape@@QAE@AAVCTCShapeManager@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00761B90, 59 bytes; nothing in Fable.exe refers to it, because UpdateSubdivisions 0x007634E0 has it expanded.
// Name: stands in all three PDBs; public; tc_geometric_shapes.cpp 887-890 in FableWin.pdb. A function of a .cpp file, so strong.
// Callees: the copy constructor of vector<C3DVector> 0x006F0810, GetUpDirection 0x00760A70.
// The function stands in the file of UpdateSubdivisions 0x007634E0, which is included here and has all of the text.
#include "../src/compiled/00/76/NShapeCBasicShape_UpdateSubdivisions_007634e0.cpp"

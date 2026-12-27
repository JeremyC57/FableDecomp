// NShape::CSubdivisionTriangle::CSubdivisionTriangle(owner, points) -- a closed shape over these points; then its up direction is worked out
// Leaf: ??0CSubdivisionTriangle@NShape@@QAE@AAVCTCShapeManager@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00761B90, 59 bytes; nothing in Fable.exe refers to it.
// The object of the row 0x00761BD0, the class's destructor, writes it.
// Name: stands in all three PDBs; public; tc_geometric_shapes.cpp 887-890 in FableWin.pdb, the destructor behind it (894-896).
// UpdateSubdivisions 0x007634E0 has it expanded; so the body stays in engine/NShape_CSubdivisionTriangle.h and this is a pick-any copy.
// Callees: the copy constructor of vector<C3DVector> 0x006F0810, GetUpDirection 0x00760A70.
#include "../src/compiled/00/76/NShapeCShape_CShape_00761bd0.cpp"

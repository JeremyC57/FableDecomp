// NShape::CSubdivisionTriangle::~CSubdivisionTriangle() -- empty: the bases' inline destructors free the selected-point and point vectors at +0x14 / +0x08
// Leaf: ??1CSubdivisionTriangle@NShape@@UAE@XZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00761BD0, 43 bytes. It stands directly behind the class's constructor 0x00761B90 (which stores the class table 0x0126A240),
//   as in Ego_r.pdb (tc_geometric_shapes.obj, constructor #34, this #35, then CTrack's constructor #36 = 0x00761F40). Both PDBs: ??1CSubdivisionTriangle@NShape@@UAE@XZ,
//   written. The two bases have the same bytes in copies of their own: ~CShape 0x00764F70, ~CClosedShapeBase 0x00765050.
// Callees: free @ 0x00BFEA14 twice.
// Shape: the stores of the tables 0x0126A240 and 0x0126A224 are dead and dropped; only the store of CShape's 0x0126A208 stays.
// tc_geometric_shapes.cpp 894-896 in FableWin.pdb.
// The function stands in the file of UpdateSubdivisions 0x007634E0, which is included here and has all of the text.
#include "../src/compiled/00/76/NShapeCBasicShape_UpdateSubdivisions_007634e0.cpp"

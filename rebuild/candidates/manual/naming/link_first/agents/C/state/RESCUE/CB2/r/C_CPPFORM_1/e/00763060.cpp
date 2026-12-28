// NShape::FractureShape(test_shape, circ, convex_shapes, concave_shapes) -- cut one triangle off the shape, or turn the order of its points around when none can be cut
// Leaf: ?FractureShape@NShape@@YIXABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@AAW4ECirculationOrder@1@AAV?$vector@V?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@V?$allocator@V?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@2@@3@2@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00763060, 1146 bytes. Name: FableWin.pdb; tc_geometric_shapes.cpp 189-293.
// Callees: IsLineIntersectingWithOthersInList 0x00760020, IsTriangleWithPointsInside 0x00760190, functions of vector<C3DVector> and of vector<vector<C3DVector> >.
// The function stands in the file of UpdateSubdivisions 0x007634E0, which is included here and has all of the text.
#include "../src/compiled/00/76/NShapeCBasicShape_UpdateSubdivisions_007634e0.cpp"

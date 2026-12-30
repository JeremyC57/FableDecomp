// NShape::FractureShape(test_shape, circ, convex_shapes, concave_shapes) -- cut one triangle off the shape: the triangle goes to convex_shapes, each of the two
//   parts beside it that has three points or more to concave_shapes. When no triangle fits and circ is clockwise, circ becomes anticlockwise and the unchanged shape goes
//   to concave_shapes, to be tried again; when circ is anticlockwise already, nothing is stored and the shape is dropped. The points are never put in another order.
// Leaf: ?FractureShape@NShape@@YIXABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@AAW4ECirculationOrder@1@AAV?$vector@V?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@V?$allocator@V?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@2@@3@2@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00763060, 1146 bytes. Name: FableWin.pdb; tc_geometric_shapes.cpp 189-293.
// Callees: std::__find_if 0x00763F50 (it runs CIsPointFinalLinkInTriangleWithMatchingCirculation), IsLineIntersectingWithOthersInList 0x00760020,
//   IsTriangleWithPointsInside 0x00760190, std::__copy 0x0074CA20 (from erase), the copy constructor 0x006F0810 and _M_insert_overflow 0x0066E370 of vector<C3DVector>,
//   push_back 0x00765C80 and _M_insert_overflow 0x00765B70 of vector<vector<C3DVector> >, free 0x00BFEA14.
// The function stands in the file of UpdateSubdivisions 0x007634E0, which is included here and has all of the text.
#include "../src/compiled/00/76/NShapeCBasicShape_UpdateSubdivisions_007634e0.cpp"

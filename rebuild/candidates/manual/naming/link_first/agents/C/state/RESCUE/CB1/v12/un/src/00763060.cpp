// NShape::FractureShape(const std::vector<C3DVector>&, ECirculationOrder&, std::vector<std::vector<C3DVector> >&, std::vector<std::vector<C3DVector> >&)
// -- ear-clip one triangle off the polygon test_shape: from the first two points a, b, find_if the first later point that closes a triangle with
// the matching circulation, accept it when neither new edge crosses the polygon (IsLineIntersectingWithOthersInList) and no polygon point lies
// inside (IsTriangleWithPointsInside); push that triangle onto convex_shapes and the two remaining pieces (when more than two points) onto
// concave_shapes. With no ear found, a clockwise pass flips circ to anticlockwise and requeues test_shape.
// Retail: Fable.exe 0x00763060, 1146 bytes, __fastcall (test_shape in ecx, circ in edx, convex_shapes / concave_shapes on the stack, `ret 8`),
// frame 0x5c, no EH frame; the NShape TU (0x00760020 IsLineIntersectingWithOthersInList, 0x00760190 IsTriangleWithPointsInside, ... this row, 0x007634E0
// CBasicShape::UpdateSubdivisions, its only caller).
// Callees: 0x00763F50 std::__find_if<C3DVector*, CIsPointFinalLinkInTriangleWithMatchingCirculation> (random-access), 0x00760020, 0x00760190,
// 0x006F0810 vector<C3DVector> copy ctor, 0x0066E370 vector<C3DVector>::_M_insert_overflow, 0x00765C80 / 0x00765B70 vector<vector<C3DVector> >
// push_back / _M_insert_overflow, 0x0074CA20 std::__copy<C3DVector*> (erase), 0x00BFEA14 free.
// Identity: ?FractureShape@NShape@@... verbatim in Ego_r.pdb (release\tc_geometric_shapes.obj, S_GPROC32 at 00774200) and FableWin.pdb (025D4510).
// Text: Codex pass 26 (in 0x007634E0's TU). AUTH8 (VC10 odall10 --stl against Ego_d.pdb): lines 195-241 and all 23 named locals Ego_d-exact.
// Leaf: ?FractureShape@NShape@@YIXABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@AAW4ECirculationOrder@1@AAV?$vector@V?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@V?$allocator@V?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@2@@3@2@Z
// Flags: /Gr
// TU: Option S, one compiland with 0x007634E0 CBasicShape::UpdateSubdivisions (Ego_r and FableWin: tc_geometric_shapes.obj); this row adds no code.
#include "../src/compiled/00/76/NShapeCBasicShape_UpdateSubdivisions_007634e0.cpp"

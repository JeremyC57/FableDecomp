// QuadricOptimiserInternals::CQuadric::operator+=(const CQuadric&) -- add another quadric error matrix term by term (AA..DD and Weight)
// Leaf: ??YCQuadric@QuadricOptimiserInternals@@QAEXABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC6E80, length 103 bytes (padded to 112). No callees.
// Name: Ego_r.pdb 0x00C5F740 (103 bytes), FableWin.pdb 0x034BFC50 and Ego_d.pdb ??YCQuadric@QuadricOptimiserInternals@@QAEXABV01@@Z (self unchanged).
// Layout: the PDB QuadricOptimiserInternals::CQuadric is eleven doubles (AA, AB, AC, AD, BB, BC, BD, CC, CD, DD, Weight;
// 0x58 bytes), as in the landed operator*= (0x00AC6EF0).
// Shape: each term is `fld qword [other] ; fadd qword [this] ; fstp qword [this]` in declaration order (VC7.1's `m += o.m`
// loads the right operand first and adds the member in memory).
// Unit: the body is in the file of its caller 0x00AC92C0, which needs it visible; the row is that file. Bytes unchanged.
#include "../src/compiled/00/ac/QuadricOptimiserInternalsCOptimisedPrimitive_ComputeContraction_00ac92c0.cpp"

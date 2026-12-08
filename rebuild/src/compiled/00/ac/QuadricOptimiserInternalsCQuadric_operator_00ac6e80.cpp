// QuadricOptimiserInternals::CQuadric::operator+=(const CQuadric&) -- add another quadric error matrix term by term (AA..DD and Weight)
// Leaf: ??YCQuadric@QuadricOptimiserInternals@@QAEXABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC6E80, length 103 bytes (padded to 112). No callees.
// Name: Ego_r.pdb 0x00C5F740 (103 bytes) + FableWin.pdb 0x034BFC50 ??YCQuadric@QuadricOptimiserInternals@@QAEXABV01@@Z (self unchanged).
// Layout: the PDB QuadricOptimiserInternals::CQuadric is eleven doubles (AA, AB, AC, AD, BB, BC, BD, CC, CD, DD, Weight;
// 0x58 bytes), as in the landed operator*= (0x00AC6EF0).
// Shape: each term is `fld qword [other] ; fadd qword [this] ; fstp qword [this]` in declaration order (VC7.1's `m += o.m`
// loads the right operand first and adds the member in memory).
// Model: NFB10 run quad (account B's acctB_b12ab8 R3 debt: B's 0x00ACCBF0 keeps a same-TU strong copy of this function until this row
//   is on the shared Quadric headers): the local CQuadric class is replaced by the shared engine/QuadricOptimiserTypes.h CQuadric
//   (eleven doubles; operator+= declared there unconditionally, no opt-in needed).
#include "engine/QuadricOptimiserTypes.h"

namespace QuadricOptimiserInternals {

void CQuadric::operator+=(const CQuadric& other)
{
    AA += other.AA;
    AB += other.AB;
    AC += other.AC;
    AD += other.AD;
    BB += other.BB;
    BC += other.BC;
    BD += other.BD;
    CC += other.CC;
    CD += other.CD;
    DD += other.DD;
    Weight += other.Weight;
}

}

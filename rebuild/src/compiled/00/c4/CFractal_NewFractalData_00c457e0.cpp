// CAmbientCube::ResetDistances(const CFloatPair& range) -- gives each of the eight corners the far end of the range as the closest listener distance seen
// Leaf: ?ResetDistances@CAmbientCube@@QAEXABUCFloatPair@@@Z
// Naming (kit C_PKTABLES_5, 2026-12-25): the self was ?NewFractalData@CFractal@@QAEXPAUCFractalSource_00c457e0@@@Z. Descriptive: libpk has no PDB or RTTI.
//   Its only caller, CResourceWorld::SetOrigin 0x00C361F0, calls it on the cube that it then moves with CAmbientCube::SetCentre 0x00C458D0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C457E0, length 48 bytes.
// Callee: CFloatPair::GetY 0x00C1BD50, once for each corner. Shape: a running address in esi and a count-down in edi (eight iterations), the range kept in ebx, `ret 4`.
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_AMBIENT_CUBE_RESETDISTANCES
#include "engine/CAmbientCube.h"

void CAmbientCube::ResetDistances(const CFloatPair& range)
{
    for (int i = 0; i < 8; ++i)
        m_apexes[i].m_minDistance = range.GetY();
}

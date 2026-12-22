// filter3dGetIndex(float fAzimuth, float fElevation) -- the GameCODA filter index of a direction: azimuth quantised to 3-degree steps near the horizon (|elevation| < 33), 6-degree steps up to |elevation| < 63 and 12-degree steps above, elevation to 6-degree steps, indexing a 121 x 31 table of unsigned shorts
// Leaf: _filter3dGetIndex
// Retail-asm: 0x00C40026 `fld dword ptr [esp]` + 0x00C40029 `fistp dword ptr [esp+4]` (and 0x00C40062/0x00C40066, 0x00C4009E/0x00C400A2) -- libpk's inline-assembly float-to-long helper RoundHalfDownToLong (landed 0x00C3FF70, whose own body runs the same `fld`/`fistp dword` pair) expanded in place; VC7.1 C++ `(long)x` calls __ftol2 and /QIfist emits `fistp qword`, so the bare dword fistp is the original's inline-asm.
// Helper (2026-11-03 asm twins): the retail inline-asm block is the shared libpk/FtoL.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3FF90, 318 bytes, __cdecl, int in eax (the table word zero-extended).
// Name (one source): GameCODA SDK Filter3d.obj (C source Filter3d.c) _filter3dGetIndex, `static int filter3dGetIndex(float fAzimuth,
//   float fElevation)`, locals azIndex and elIndex, 318 bytes; no PDB has it. It is external here because its caller is another row.
//   The table 0x012B5E10 is that object's static filterIndexTable: 7,502 bytes, all equal to retail's.
//   The only caller 0x00C4013D (in 0x00C400D0) scales the result by 0x34 into a pair of 52-byte filter records.
// Callees: RoundHalfDownToLong 0x00C3FF70 (__cdecl; the first call stays out of line, VC7.1 expands the other three -- the
//   same-TU body below is the landed source of that real retail callee; the SDK calls it sal_ftoi).
// Shape: the `>= 63 || < -63` / `>= 33 || < -33` tests are written with the wide band first; VC7.1 lays the 3-degree branch
//   out first (`test ah,1 ; je` / `test ah,5 ; jnp`).
#define FABLE_RETAIL_FILTER3D
#include "engine/CSalHrtf.h"
#include "libpk/FtoL.h"

long __cdecl RoundHalfDownToLong(float value)   // 0x00C3FF70: same-TU body of the landed retail callee (stand-in, not this row)
{
    long result = FtoL(value - 0.5f);
    if (result < 0)
        ++result;
    return result;
}

extern "C" int __cdecl filter3dGetIndex(float fAzimuth, float fElevation)
{
    int azIndex;
    if (fElevation >= 63.0f || fElevation < -63.0f)
        azIndex = RoundHalfDownToLong(fAzimuth - -180.0f + 6.0f) / 12 * 4;
    else if (fElevation >= 33.0f || fElevation < -33.0f)
        azIndex = RoundHalfDownToLong(fAzimuth - -180.0f + 3.0f) / 6 * 2;
    else
        azIndex = RoundHalfDownToLong(fAzimuth - -180.0f + 1.5f) / 3;
    int elIndex = RoundHalfDownToLong(fElevation - -90.0f + 3.0f) / 6;
    return filterIndexTable[azIndex * 31 + elIndex];
}

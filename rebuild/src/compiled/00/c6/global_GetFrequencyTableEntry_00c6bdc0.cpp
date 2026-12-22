// macroFXGetITD(const float fAzimuth, const float fElevation) -- GameCODA MacroFX: the table entry of a direction, azimuth in 3-degree steps by magnitude (row) and elevation in 6-degree steps from -90 (column)
// Leaf: ?macroFXGetITD@@YAIMM@Z
// Retail-asm: 0x00C6BDEC / 0x00C6BE05 `fld dword ptr [esp+8]` ; 0x00C6BDF0 / 0x00C6BE09 `fistp dword ptr [esp]` ; 0x00C6BE34 `fld dword ptr [esp+8]` ; 0x00C6BE38 `fistp dword ptr [esp+0Ch]` -- libpk's inline-assembly truncation helper (rasm1 family (a)) expanded three times: the value less 0.5 is stored to the dead `fAzimuth` argument slot (the helper's by-value parameter) and reloaded for a bare dword fistp into a frame word (the first result in the local, the second in the dead `fElevation` slot), then the C++ `< 0 ? +1` fix-up (`test ; jge ; inc`); VC7.1 C++ `(long)x` calls __ftol2, /QIfist emits `fistp qword` and /arch:SSE2 cvttss2si (rasm1 probe family (a)). The sign test, the arithmetic and the table read are C++.
// Helper (2026-11-05 asm migration): the bare `fld` / `fistp dword` block is libpk's FtoL in the shared libpk/FtoL.h (byte-matching
//   path + FABLE_PORTABLE twin); the row has no asm of its own. C++/intrinsic attempts: the batch ATTEMPTS.tsv, family FISTP.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C6BDC0, 146 bytes (+14 int3), __cdecl, plain `ret`. Constants (all pool literals): 0.0f @ 0x0122DEDC,
//   0.5f @ 0x0122F59C, 1/3 @ 0x0125A4DC, -90.0f @ 0x012B7B60, 1/6 @ 0x0125D640; the byte table @
//   0x012B9610 (31 columns). Called from 0x00C6BECB.
// Name (one source): GameCODA SDK SalMacroFx.obj (SalMacroFx.cpp) ?macroFXGetITD@@YAIMM@Z, `static unsigned int macroFXGetITD(const float
//   fAzimuth, const float fElevation)`, 146 bytes, locals azIndex, elIndex, itd. The table is that object's static itdTable, unsigned
//   char[61][31], 1,891 bytes, all equal to retail's. External here because its caller 0x00C6BE60 is another row. No PDB has them.
// TU: 0x00C6BE60 SAL_CalcMacroFxGains follows directly in retail and in the SDK object; its row includes this file.
// libpk's inline-assembly truncation helper: round-to-nearest of (x - 0.5) by a bare fistp, corrected to truncation for negatives
#include <math.h>
#include "fable_compiler.h"
#include "libpk/FtoL.h"
#include "engine/SalMacroFx.h"   // itdTable, macroFXNearGain, macroFXFarGain
FABLE_FORCEINLINE long FloatToLongTrunc(float value)
{
    long result;
    value = value - 0.5f;
    LIBPK_FTOL(result, value);
    if (result < 0)
        ++result;
    return result;
}
static const float kOctaveScale = 1.0f / 3.0f;              // 0x3EAAAAAB @ 0x0125A4DC (a pool constant: the fmul operand)
static const float kMinLevel = -90.0f;                      // 0xC2B40000 @ 0x012B7B60
static const float kLevelScale = 1.0f / 6.0f;               // 0x3E2AAAAB @ 0x0125D640
unsigned int __cdecl macroFXGetITD(const float fAzimuth, const float fElevation)
{
    int azIndex;
    if (fAzimuth < 0.0f)
        azIndex = FloatToLongTrunc(0.5f - fAzimuth * kOctaveScale);
    else
        azIndex = FloatToLongTrunc(fAzimuth * kOctaveScale + 0.5f);
    int elIndex = FloatToLongTrunc((fElevation - kMinLevel) * kLevelScale + 0.5f);
    return itdTable[azIndex][elIndex];
}

// 0x00C6BE60. With the body of macroFXGetITD above in the unit the column stays in edx across the call, as in retail.
void __cdecl SAL_CalcMacroFxGains(float fAzimuth, float fElevation, float fDistance, float fMacroFx, float* pfGains)
{
    if (fMacroFx == 0.0f) {
        pfGains[0] = 1.0f;
        pfGains[1] = 1.0f;
        return;
    }
    unsigned long column = FloatToLongTrunc(fDistance * 100.0f);
    if (column >= 100) {
        pfGains[0] = 1.0f;
        pfGains[1] = 1.0f;
        return;
    }
    if (column < 20)
        column = 20;
    column -= 20;
    unsigned int itd = macroFXGetITD(fAzimuth, fElevation);
    if (fAzimuth < 0.0f) {
        pfGains[0] = macroFXNearGain[itd][column];
        pfGains[1] = macroFXFarGain[itd][column];
    } else {
        pfGains[0] = macroFXFarGain[itd][column];
        pfGains[1] = macroFXNearGain[itd][column];
    }
    pfGains[0] = (float)pow(pfGains[0], fMacroFx);
    pfGains[1] = (float)pow(pfGains[1], fMacroFx);
}

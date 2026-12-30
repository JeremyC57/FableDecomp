// sal_gainToLevel(float gain) -- -10000 mB (silence) for a zero gain; otherwise 2000 * log10(gain) rounded with the FPU's current rounding mode and not below -10000
// Grade: RELOCATION_MATCH (2 grades) -- rasm1 retail_asm: C++ body + a minimal 2-instruction inline-asm (no control flow) + the Retail-asm evidence line
// Leaf: ?sal_gainToLevel@@YAHM@Z
// Retail-asm: 0x00C40F78 `fld dword ptr [esp+8]` + 0x00C40F7C `fistp dword ptr [esp]` -- libpk's inline-assembly float-to-long block (the product is stored back to the `amplitude` argument slot because the asm reads it, the result lands in the `push ecx` word); VC7.1 C++ `(long)x` calls __ftol2 and /QIfist (RTM 3077 and QFE 4035, with /Op, /Og or /G5-/G7) emits `fistp qword` into an 8-byte slot, /arch:SSE2 a cvttss2si: no C/C++ form gives the bare dword fistp, so it is the original's inline-asm. The log10 (`fldlg2 ; fxch ; fyl2x`) is the compiler's intrinsic expansion, not asm.
// Helper (2026-11-03 asm twins): the retail inline-asm block is the shared libpk/FtoL.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C40F50, 64 bytes, __cdecl, long in eax.
// Library: libpk audio (no PDB/RTTI); descriptive name. Called once, from 0x00C424FD. Constants: 0x0122DEDC = 0.0f,
//   0x012A2AD4 = 2000.0f. The manifest's "Math_ComputeLogValue" is propagated.
#include "libpk/FtoL.h"
#pragma intrinsic(log10)
extern "C" double __cdecl log10(double x);

inline int __cdecl sal_gainToLevel(float amplitude)
{
    if (amplitude != 0.0f) {
        long result = FtoL((float)log10(amplitude) * 2000.0f);
        if (result >= -10000)
            return result;
    }
    return -10000;
}

// Fidelity: scaffolding, not retail. sal_gainToLevel is a pick-any function of three objects of the SDK's CODAApi.lib, so it is inline; this helper takes its address, so that the compiler writes it.
namespace {
int (__cdecl* GainToLevelAddress())(float) { return &sal_gainToLevel; }
}

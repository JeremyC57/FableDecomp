// GFRoundFloatNear(float value, long places) -- round value to the given number of decimal places: scale = 10^places (1.0f times 10.0f per place), value * scale rounded to the nearest integer, divided back by scale
// Grade: RELOCATION_MATCH (1 grade) -- rasm1 retail_asm: C++ body + a minimal 2-instruction inline-asm (no control flow) + the Retail-asm evidence line
// Retail-asm: 0x005CC552 `fstp [esp+0Ch]` / 0x005CC556 `fld dword ptr [esp+0Ch]` + 0x005CC55A `fistp dword ptr [esp+4]` -- the engine's inline-assembly float-to-long helper (the product stored to its by-value copy in the dead `value` slot and reloaded, a bare dword fistp into a frame word; the asm barrier also spills `scale` to [esp]). VC7.1 C++ `(long)x` calls __ftol2 and /QIfist (RTM 3077 and QFE 4035, with /Op, /Og or /G5-/G7) emits `fistp qword` into an 8-byte slot, /arch:SSE2 a cvttss2si: no C/C++ form gives the bare dword fistp, so it is the original's inline-asm.
// Helper (2026-11-03 asm twins): the retail inline-asm block is the shared engine/GFFloatToLongNear.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
// Leaf: ?GFRoundFloatNear@@YIMMJ@Z
// Retail: Fable.exe @ 0x005CC530, 59 bytes, `ret 4`: __fastcall (places in ecx, the float on the stack), result in st(0). No
//   direct callers (xref finds none).
// Name (acctB_b12b19 queue line, NFB14 2026-12-08): FableWin.pdb ?GFRoundFloatNear@@YIMMJ@Z @0x021BC850 (float __fastcall
//   GFRoundFloatNear(float, long)); not in Ego_r or the carved Ego_d names: one PDB, used as proven. The same body: the shared
//   engine/GFPackFloat.h GFRoundFloatNear text compiles to a 59-byte COMDAT pk-EQ to this address (B's row 0x00B1BC80 object).
//   Was the catalog's descriptive RoundToDecimalPlaces(long, float); the fastcall register use is the same either way.
// Constants: 0x0122DED8 = 1.0f (the scale's start), 0x01237F0C = 10.0f (one decimal place).
// Body: the engine/GFPackFloat.h text written out of line (the GFPackFloat 0x00AF8D50 precedent: the header's functions are
//   __forceinline, so the row defines the plain function); the scale lives in st(0) through the loop with `fst [esp]` copies on
//   both paths; the division reads the frame copy.
#include "engine/GFFloatToLongNear.h"

float __fastcall GFRoundFloatNear(float value, long places)
{
    float scale = 1.0f;
    for (long i = places; i != 0; --i)
        scale *= 10.0f;
    return GFFloatToLongNear(value * scale) / scale;
}

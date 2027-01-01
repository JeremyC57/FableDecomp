#ifndef FABLE_ENGINE_GFSIN_H
#define FABLE_ENGINE_GFSIN_H
#include "fable_compiler.h"
#include <math.h>
#ifdef _MSC_VER
#pragma intrinsic(sin)
#endif
// Original PDB signature ?GFSin@@YINM@Z; donor01dcb5d0 scales the float angle
// by the float two-pi value promoted to double before the CRT sine call.
// The factor is the compiler's constant at 0x0124F2B8: the float 6.2831855f as a double. No PDB names it.
#ifdef FABLE_RETAIL_TRIG_GROUPED_RESULT
// FableWin calls the double CRT sin after scaling by the original float two-pi value.
inline double FABLE_FASTCALL GFSin(float angle) {
    return (sin(angle * static_cast<double>(6.2831855f)));
}
#else
inline double FABLE_FASTCALL GFSin(float angle) { return sin(angle*(double)6.2831855f); }
#endif
#endif

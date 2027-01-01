#ifndef FABLE_ENGINE_GFCOS_H
#define FABLE_ENGINE_GFCOS_H
#include "fable_compiler.h"
#include <math.h>
#ifdef _MSC_VER
#pragma intrinsic(cos)
#endif
// Both PDBs declare double fastcall GFCos(float); original FableWin01d9e180 scales by the float two-pi value promoted to double.
// The factor is the compiler's constant at 0x0124F2B8: the float 6.2831855f as a double. No PDB names it.
#ifdef FABLE_RETAIL_TRIG_GROUPED_RESULT
// FableWin calls the double CRT cos after scaling by the original float two-pi value.
inline double FABLE_FASTCALL GFCos(float angle) {
    return (cos(angle * static_cast<double>(6.2831855f)));
}
#else
inline double FABLE_FASTCALL GFCos(float angle){return cos(angle*(double)6.2831855f);}
#endif
#endif

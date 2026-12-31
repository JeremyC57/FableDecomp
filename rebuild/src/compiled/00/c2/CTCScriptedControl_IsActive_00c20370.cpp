// Leaf: ??8@YIHABUCSoundPosition@@0@Z
// operator==(const CSoundPosition&, const CSoundPosition&) -- two positions are equal when the flag Relative and the three coordinates are
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C20370. Descriptive name (libpk has no PDB). Callee: C3DVector::operator== 0x00C256F0.
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_C3DVECTOR_OPERATOR_EQ_BOOL_ONE
#include "libpk/CSoundPosition.h"

int __fastcall operator==(const CSoundPosition& first, const CSoundPosition& second)
{
    if (first.Relative == second.Relative) {
        if (first.Position == second.Position)
            return 1;
    }
    return 0;
}

// CASoundBank::IsAtmos() -- the base bank is no atmosphere bank: false
// Leaf: ?IsAtmos@CASoundBank@@UAEEXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0BD30, thiscall.
// Name (descriptive, rebuild/oracles/descriptive_names.tsv): no PDB lists the methods of this interface. Slot 10 of CASoundBank's table 0x0129C9AC; the override 0x00A0BDE0
//   returns the flag that slot 8 (SetAtmos, used by RegisterAtmosSoundBank) sets.
#define FABLE_RETAIL_SOUND_BANK_ATMOS_FLAG_PASS32
#define FABLE_RETAIL_CASOUNDBANK_ATMOS_QUERIES
#include "engine/CASoundBank.h"

unsigned char CASoundBank::IsAtmos()
{
    return false;
}

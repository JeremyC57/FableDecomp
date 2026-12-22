// CSoundBankLH::IsAtmos() -- the atmosphere flag (+0x1C)
// Leaf: ?IsAtmos@CSoundBankLH@@UAEEXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0BDE0, thiscall.
// Name (descriptive, rebuild/oracles/descriptive_names.tsv): no PDB lists the methods of this interface. Slot 10 of the CSoundBankLH table 0x0129C9DC; slot 8 (SetAtmos, used by
//   RegisterAtmosSoundBank) sets the byte this returns. The base slot is 0x00A0BD30.
#define FABLE_RETAIL_SOUND_BANK_ATMOS_FLAG_PASS32
#define FABLE_RETAIL_CASOUNDBANK_ATMOS_QUERIES
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CSoundBankLH.h"

unsigned char CSoundBankLH::IsAtmos()
{
    return Atmos;
}

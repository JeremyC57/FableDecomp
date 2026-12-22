// CASoundBank::IsSoundEventValid(const CCharString& name) -- the base bank knows no sound events: false
// Leaf: ?IsSoundEventValid@CASoundBank@@UAEEABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0BD20, thiscall.
// Name (descriptive, rebuild/oracles/descriptive_names.tsv): no PDB lists the methods of this interface. Slot 9 of CASoundBank's table 0x0129C9AC; the override of the same
//   slot is the landed CSoundBankLH::IsSoundEventValid 0x00A0BA40.
#define FABLE_RETAIL_SOUND_BANK_ATMOS_FLAG_PASS32
#define FABLE_RETAIL_CASOUNDBANK_ATMOS_QUERIES
#include "engine/CASoundBank.h"

unsigned char CASoundBank::IsSoundEventValid(const CCharString&)
{
    return false;
}

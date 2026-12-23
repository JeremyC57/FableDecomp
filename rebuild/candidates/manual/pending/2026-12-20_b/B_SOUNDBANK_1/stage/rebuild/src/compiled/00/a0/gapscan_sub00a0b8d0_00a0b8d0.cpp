// CSoundBankLH::IsSoundDataLoaded(long, bool) const -- always true
// Leaf: ?IsSoundDataLoaded@CSoundBankLH@@UBE_NJ_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0B8D0, 5 bytes, thiscall. Slot 5 of the table 0x0129C9DC.
// Name: the record of CASoundBank in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (slot 5 there); CSoundBankLH itself is in no PDB, the override carries the name.
#define FABLE_RETAIL_CSOUNDBANKLH_CLASS
#include "engine/CSoundBankLH.h"

bool CSoundBankLH::IsSoundDataLoaded(long, bool) const
{
    return true;
}

// CSoundBankLH::IsAtmosBank() const -- the flag that SetAsAtmosBank sets
// Leaf: ?IsAtmosBank@CSoundBankLH@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0BDE0, 4 bytes, thiscall. Slot 10 of the table 0x0129C9DC.
// Name: the record of CASoundBank in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (slot 10 there); CSoundBankLH itself is in no PDB, the override carries the name.
#define FABLE_RETAIL_CSOUNDBANKLH_CLASS
#include "engine/CSoundBankLH.h"

bool CSoundBankLH::IsAtmosBank() const
{
    return Atmos;
}

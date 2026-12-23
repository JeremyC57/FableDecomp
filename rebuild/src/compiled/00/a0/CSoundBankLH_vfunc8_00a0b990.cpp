// CSoundBankLH::SetAsAtmosBank() -- mark this bank as an atmosphere bank
// Leaf: ?SetAsAtmosBank@CSoundBankLH@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0B990, 5 bytes, thiscall. Slot 8 of the table 0x0129C9DC.
// Name: the record of CASoundBank in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (slot 8 there); CSoundBankLH itself is in no PDB, the override carries the name.
#define FABLE_RETAIL_CSOUNDBANKLH_CLASS
#include "engine/CSoundBankLH.h"

void CSoundBankLH::SetAsAtmosBank()
{
    Atmos = true;
}

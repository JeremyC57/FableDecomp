// CSoundBankLH::SetAtmosVolume(float) -- does nothing
// Leaf: ?SetAtmosVolume@CSoundBankLH@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0B980, 3 bytes, thiscall. Slot 7 of the table 0x0129C9DC.
// Name: the record of CASoundBank in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (slot 7 there); CSoundBankLH itself is in no PDB, the override carries the name.
#define FABLE_RETAIL_CSOUNDBANKLH_CLASS
#include "engine/CSoundBankLH.h"

void CSoundBankLH::SetAtmosVolume(float)
{
}

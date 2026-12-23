// CSoundBankLH::GetSoundData(long, bool) const -- this bank hands out no sound data: a null pointer
// Leaf: ?GetSoundData@CSoundBankLH@@UBE?AV?$CCountedPointer@$$CBVCASoundBankSoundData@@@@J_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0BA20, 20 bytes, thiscall. Slot 4 of the table 0x0129C9DC.
// Name: the record of CASoundBank in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (slot 4 there); CSoundBankLH itself is in no PDB, the override carries the name.
#define FABLE_RETAIL_CSOUNDBANKLH_CLASS
#include "engine/CSoundBankLH.h"

CCountedPointer<const CASoundBankSoundData> CSoundBankLH::GetSoundData(long, bool) const
{
    return CCountedPointer<const CASoundBankSoundData>();
}

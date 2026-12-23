// CSoundBankLH::SetBinaryLocation(const CWideString& location) -- tell the library bank where its sound data is
// Leaf: ?SetBinaryLocation@CSoundBankLH@@UAEXABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0B6E0, 34 bytes, thiscall. Slot 3 of the table 0x0129C9DC.
// Name: the record of CASoundBank in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (slot 3 there); CSoundBankLH itself is in no PDB, the override carries the name.
// Callees: CWideString::GetAsCharArray 0x0099AF10, LHA::CBank::SetBinaryLocation (+0x14).
#include "fable_string.h"
#define FABLE_RETAIL_CSOUNDBANKLH_CLASS
#include "engine/CSoundBankLH.h"

void CSoundBankLH::SetBinaryLocation(const CWideString& location)
{
    if (BackendBank)
        BackendBank->SetBinaryLocation(location.GetAsCharArray());
}

// CSoundBankLH::GetAudioDriverCount() const -- number of sounds in the library bank; 0 when no bank is open
// Leaf: ?GetAudioDriverCount@CSoundBankLH@@UBEIXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0B8E0, 17 bytes, thiscall. Slot 11 of the table 0x0129C9DC.
// Name (descriptive, rebuild/oracles/descriptive_names.tsv): the slot is not in the base class record, and CSoundBankLH is in no PDB. The body only returns
//   LHA::CBank::GetAudioDriverCount (slot 1 of the library bank; FableWin.pdb, Ego_r.pdb), so it has that name.
#define FABLE_RETAIL_CSOUNDBANKLH_CLASS
#include "engine/CSoundBankLH.h"

unsigned int CSoundBankLH::GetAudioDriverCount() const
{
    if (BackendBank)
        return BackendBank->GetAudioDriverCount();
    return 0;
}

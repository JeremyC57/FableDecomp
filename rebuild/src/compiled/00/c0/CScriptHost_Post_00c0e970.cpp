// CStreamSoundBank::DeleteMe(): the sound system takes the bank out of use and deletes it.
// Leaf: ?DeleteMe@CStreamSoundBank@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0E970, 10 bytes.
// Identity: slot 0 of table 0x012B25A8, which implements LHA::CBank (class records of Ego_r.pdb and FableWin.pdb): the name is the interface's.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the function was Post, and its mangled name held the bank's older descriptive class name.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"
#include "libpk/CSoundSystemOwner.h"

void CStreamSoundBank::DeleteMe()
{
    m_pSystem->DeleteBank(this);
}

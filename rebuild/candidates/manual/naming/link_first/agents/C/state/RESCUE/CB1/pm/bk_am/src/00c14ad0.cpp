// PKCDeferredBank::DeleteBankChannels(LHA::CBank*) -- as long as the system still has a channel that plays a group of the bank, tells the channel's atmosphere to delete it
// Leaf: ?DeleteBankChannels@PKCDeferredBank@@QAEXPAVCBank@LHA@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14AD0, 67 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. The list at +0x40 (table 0x012B28D8) is keyed by the first word of a channel's driver group, the bank (comparators 0x00C155F0 and 0x00C15640; CDriverGroup's constructor 0x00C1E6D0). The only caller, 0x00C08940, passes the bank it is about to delete.
// Naming (kit C_ATMOS_1, 2026-12-23): the self was ?ReleaseTarget@CEntryOwner_00c14ad0@@QAEXPAX@Z.
#include "libpk/CSoundAtmos.h"

void PKCDeferredBank::DeleteBankChannels(LHA::CBank* bank)
{
    for (CSoundAtmosChannel* channel = m_channels.FindBankChannel(bank); channel; channel = m_channels.FindBankChannel(bank))
        channel->m_pAtmos->DeleteChannel(channel);
}

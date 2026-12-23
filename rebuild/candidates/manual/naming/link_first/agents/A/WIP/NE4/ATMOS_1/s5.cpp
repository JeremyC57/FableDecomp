#include "libpk/CSoundAtmos.h"
void PKCDeferredBank::DeleteBankChannels(LHA::CBank* bank)
{
    for (CSoundAtmosChannel* channel = m_channels.FindBankChannel(bank); channel; channel = m_channels.FindBankChannel(bank))
        channel->m_pAtmos->DeleteChannel(channel);
}

#include "libpk/CSoundAtmos.h"
void PKCDeferredBank::DeleteBankChannels(LHA::CBank* bank)
{
    CSoundAtmosChannel* channel;
    while ((channel = m_channels.FindByKey(bank)) != 0)
        channel->m_pAtmos->DeleteChannel(channel);
}

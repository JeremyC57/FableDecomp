#include "libpk/CSoundAtmos.h"
CSoundAtmos::CSoundAtmos(PKCDeferredBank* system)
    : m_pSystem(system), m_channels(0)
{
    m_pSystem->m_atmospheres.Add(this);
}
void Emit() { new CSoundAtmosChannelList(0); }

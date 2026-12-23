#define FABLE_RETAIL_FLAG_OVERRIDE_DESTRUCTOR_DECLARED
#include "libpk/CSoundAtmos.h"
CSoundAtmosChannel::CSoundAtmosChannel(CSoundAtmos* atmos, CDriverGroup* group, float gain)
    : m_pAtmos(atmos), m_pGroup(group)
{
    m_gain.SetImmediate(gain);
    m_pAtmos->m_channels.Add(this);
    m_pAtmos->m_pSystem->m_channels.Add(this);
}

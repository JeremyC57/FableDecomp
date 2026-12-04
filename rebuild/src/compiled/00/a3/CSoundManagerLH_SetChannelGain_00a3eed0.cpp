// Leaf: ?SetChannelGain@CSoundManagerLH@@UAE_NABVCCharString@@0MM@Z
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CSoundManagerLH.h"

bool CSoundManagerLH::SetChannelGain(const CCharString& atmosName, const CCharString& channelName, float gain,float time)
{
    CSoundAtmosChannelLH* channel=FindByNamePair(atmosName,channelName);
    if (!channel) return false;
    channel->SetGain(gain,time);
    return true;
}
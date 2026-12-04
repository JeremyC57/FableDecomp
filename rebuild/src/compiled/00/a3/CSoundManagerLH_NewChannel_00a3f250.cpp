// Flags: /Gr
#define FABLE_RETAIL_ATMOS_CHANNEL_KEY_CONSTRUCTOR
// Leaf: ?NewChannel@CSoundManagerLH@@UAE_NABVCCharString@@0JJM@Z
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "engine/CSoundManagerLH.h"
#include "engine/CSoundBankLH.h"

bool CSoundManagerLH::NewChannel(const CCharString& atmosName, const CCharString& channelName,
                                 long bank, long sample, float gain)
{
    if (FindByNamePair(atmosName,channelName)) return false;
    CSoundAtmosLH* atmos=FindByName(atmosName);
    if (!atmos) return false;
    CSoundBankLH* soundBank=static_cast<CSoundBankLH*>(GetPSoundBank(bank));
    if (!soundBank) return false;
    void* backend=soundBank->BackendBank;
    CSoundAtmosChannelLH* channel=atmos->NewChannel(backend,sample,gain);
    if (!channel) return false;
    AtmosChannels.Insert(std::pair<CCharString,CCharString>(atmosName,channelName),channel);
    AtmosChannels.Update();
    return true;
}
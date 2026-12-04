// Flags: /Gr
// Leaf: ?NewAtmos@CSoundManagerLH@@UAE_NABVCCharString@@J@Z
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#define FABLE_RETAIL_KRAKEN_PUSH_BACK_PASS31
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "engine/CSoundManagerLH.h"

static int FindFirstSetBit(unsigned long mask, unsigned long numBytes)
{
    for (unsigned long i=0; i<numBytes*8; ++i)
        if (mask & (1UL << i)) return i;
    return -1;
}

bool CSoundManagerLH::NewAtmos(const CCharString& name, long groupMask)
{
    if (!SoundSystem) return false;
    if (FindByName(name)) return false;
    CSoundAtmosLH* atmos=SoundSystem->GetAtmosFactory()->NewAtmos();
    if (!atmos) return false;
    unsigned long channels=static_cast<unsigned long>(groupMask);
    while (channels) {
        const int channel=FindFirstSetBit(channels,16);
        atmos->GetChannelSet()->SetChannel(channel,true);
        channels ^= 1UL << channel;
    }
    Atmoses.Insert(name,atmos);
    Atmoses.Update();
    return true;
}
#define FABLE_RETAIL_ATMOS_MAP_CONST_FIND
#define FABLE_RETAIL_ATMOS_CHANNEL_KEY_COMPARE
// Leaf: ?FindByNamePair@CSoundManagerLH@@QAEPAVCSoundAtmosChannelLH@@ABVCCharString@@0@Z
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "engine/CSoundManagerLH.h"
typedef std::pair<CCharString, CCharString> AtmosMapKey;
typedef CSoundAtmosChannelLH* AtmosMapValue;
typedef std::pair<AtmosMapKey, AtmosMapValue> AtmosMapEntry;
template<> const AtmosMapEntry* CVectorMap<AtmosMapKey, AtmosMapValue>::LowerBound(const AtmosMapKey&) const;

CSoundAtmosChannelLH* CSoundManagerLH::FindByNamePair(const CCharString& atmosName,const CCharString& channelName)
{
    AtmosChannelMap::const_iterator it=static_cast<const AtmosChannelMap&>(AtmosChannels).Find(std::pair<CCharString,CCharString>(atmosName,channelName));
    if (it==AtmosChannels.end()) return 0;
    return it->second;
}
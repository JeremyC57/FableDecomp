#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CSoundManagerLH.h"
#include <stdio.h>
#include <string.h>
#include <new>

typedef std::pair<CCharString, CSoundAtmosLH*> AtmosEntry;
typedef std::pair<CCharString,CCharString> ChannelKey;
typedef std::pair<ChannelKey, CSoundAtmosChannelLH*> ChannelEntry;
typedef CKeyPairCompareLess<CCharString, CSoundAtmosLH*> AtmosOrder;
typedef CKeyPairCompareLess<ChannelKey, CSoundAtmosChannelLH*> ChannelOrder;

static unsigned destroyed, assigned, channelSorts, atmosSorts, errors;
CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString() { ++destroyed; }
const CCharString& CCharString::operator=(const CCharString& s) {
    ++assigned; PStringData=s.PStringData; return *this;
}
namespace std {
template<> void __fastcall sort<ChannelEntry*, ChannelOrder>(
        ChannelEntry* begin, ChannelEntry* end, ChannelOrder) {
    ++channelSorts; if(begin!=end) ++errors;
}
template<> void __fastcall sort<AtmosEntry*, AtmosOrder>(
        AtmosEntry* begin, AtmosEntry* end, AtmosOrder) {
    ++atmosSorts; if(begin!=end) ++errors;
}
}
void CSoundAtmosLH::Release() { ++errors; }
CSoundAtmosChannelLH* CSoundAtmosLH::NewChannel(void*, long, float) { ++errors; return 0; }
long CSoundAtmosLH::Play(long,float,const C3DVector*,long,long) { ++errors; return -1; }
long CSoundAtmosLH::AddToMap(long,float,float,long,float,float) { ++errors; return -1; }
void CSoundAtmosLH::Slot3() { ++errors; }
void CSoundAtmosLH::Slot4() { ++errors; }
CSoundAtmosChannelSet* CSoundAtmosLH::GetChannelSet() { ++errors; return 0; }
class RecordingAtmos : public CSoundAtmosLH {
public:
    unsigned releases;
    RecordingAtmos() : releases(0) {}
    virtual void Release() { ++releases; }
};

template<class Entry> static void setRange(void* map, Entry* entries, unsigned count,
                                             unsigned capacity, bool dirty) {
    Entry* limits[3]={entries,entries+count,entries+capacity};
    memcpy(map,limits,sizeof(limits));
    static_cast<unsigned char*>(map)[13]=dirty;
}
static bool dirty(const void* map) { return static_cast<const unsigned char*>(map)[13]!=0; }
static bool exercise(unsigned numChannels,unsigned numAtmos,bool dirtyChannels,bool dirtyAtmos) {
    unsigned long managerStorage[(sizeof(CSoundManagerLH)+3)/4]={0};
    unsigned long channelsStorage[2*sizeof(ChannelEntry)/4];
    unsigned long atmosStorage[3*sizeof(AtmosEntry)/4];
    CSoundManagerLH* manager=reinterpret_cast<CSoundManagerLH*>(managerStorage);
    ChannelEntry* channels=reinterpret_cast<ChannelEntry*>(channelsStorage);
    AtmosEntry* atmoses=reinterpret_cast<AtmosEntry*>(atmosStorage);
    RecordingAtmos first,second;
    for(unsigned c=0;c<numChannels;++c) {
        new(channels+c) ChannelEntry();
        // A borrowed channel handle must never receive the owned-atmos release.
        channels[c].second=reinterpret_cast<CSoundAtmosChannelLH*>(&second);
    }
    for(unsigned a=0;a<numAtmos;++a) {
        new(atmoses+a) AtmosEntry();
        atmoses[a].second=a==1?&second:&first;
    }
    setRange(&manager->AtmosChannels,channels,numChannels,2,dirtyChannels);
    setRange(&manager->Atmoses,atmoses,numAtmos,3,dirtyAtmos);
    destroyed=assigned=channelSorts=atmosSorts=errors=0;
    manager->CSoundManagerLH::DeleteAllAtmoses();
    manager->CSoundManagerLH::DeleteAllAtmoses();
    return manager->AtmosChannels.begin()==channels && manager->AtmosChannels.end()==channels
        && manager->Atmoses.begin()==atmoses && manager->Atmoses.end()==atmoses
        && !dirty(&manager->AtmosChannels) && !dirty(&manager->Atmoses)
        && destroyed==2*numChannels+numAtmos && !assigned && !errors
        && channelSorts==unsigned(dirtyChannels) && atmosSorts==unsigned(dirtyAtmos)
        && first.releases==(numAtmos+1)/2 && second.releases==numAtmos/2;
}
int main() {
    for(unsigned channels=0;channels<=2;++channels)
        for(unsigned atmos=0;atmos<=3;++atmos)
            for(unsigned flags=0;flags<4;++flags)
                if(!exercise(channels,atmos,(flags&1)!=0,(flags&2)!=0)) return 1;
    puts("00a3f340_TEST PASS");
    return 0;
}
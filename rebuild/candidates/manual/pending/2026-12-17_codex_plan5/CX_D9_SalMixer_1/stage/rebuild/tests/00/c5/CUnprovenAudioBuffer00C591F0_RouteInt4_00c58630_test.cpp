#include <stdio.h>
#include <string.h>
#ifndef _MSC_VER
#define __cdecl
#define FABLE_RETAIL_PASS23_HOST_TEST_ABI
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
#define FABLE_RETAIL_CSALMIXER_DISCRETE_QUAD
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

// Only the member under test and the fixture callbacks have work to do.
extern "C" void __cdecl CodaFree(void*) {}
CCodaObjectBase::~CCodaObjectBase() {}
CSalMixer::CSalMixer() {}
CSalMixer::~CSalMixer() {}
void CSalMixer::Reset() {}
void CSalMixer::MixFrameClear() {}
void CSalMixer::MixFrame(const float*, int*) {}
void CSalMixer::MixFrame(const float*, int*, unsigned short) {}
void CSalMixer::MixFrame(const float*, int*, float) {}
void CSalMixer::MixFrame(const int*, int*) {}
void CSalMixer::MixFrame(const int*, int*, unsigned short) {}
void CSalMixer::MixFrame(const short*, int*, unsigned short) {}
void CSalMixer::MixFrameFade(const short*, int*, unsigned short, short) {}
void CSalMixer::GetFrame(short*) {}
void CSalMixer::MixFrameDiscreteQuad(const int* source)
{
    if (m_nOutputChannels == 1) {
        MixFrame(source, m_mixBufs[0], 8192);
        MixFrame(source + 128, m_mixBufs[0], 8192);
        MixFrame(source + 256, m_mixBufs[0], 8192);
        MixFrame(source + 384, m_mixBufs[0], 8192);
    } else if (m_nOutputChannels == 2) {
        MixFrame(source, m_mixBufs[0], 16384);
        MixFrame(source + 128, m_mixBufs[1], 16384);
        MixFrame(source + 256, m_mixBufs[0], 16384);
        MixFrame(source + 384, m_mixBufs[1], 16384);
    } else {
        MixFrame(source, m_mixBufs[0]);
        MixFrame(source + 128, m_mixBufs[1]);
        MixFrame(source + 256, m_mixBufs[2]);
        MixFrame(source + 384, m_mixBufs[3]);
    }
}
static const int* inputBase;static int* expectedInitial[4];static int* expectedChanged[4];static unsigned int initialChannels;static int count,bad;class Fixture:public CSalMixer{public:
    using CSalMixer::m_mixBufs;
    using CSalMixer::m_nOutputChannels;
    void Check(const int* source,int* dest,float gain,bool scaled){unsigned int d=initialChannels==1?0:initialChannels==2?(count&1):count;if(source!=inputBase+count*128||dest!=(count?expectedChanged[d]:expectedInitial[d])||scaled!=(initialChannels==1||initialChannels==2)||gain!=(initialChannels==1?8192.0f:initialChannels==2?16384.0f:0.0f))bad=1;++count;if(count==1){for(int i=0;i<4;++i)m_mixBufs[i]=expectedChanged[i];m_nOutputChannels=99;}}virtual void MixFrame(const int* s,int* d,unsigned short g){Check(s,d,(float)g,true);}virtual void MixFrame(const int* s,int* d){Check(s,d,0,false);}};int main(){Fixture owner;int input[512];int destinations[8][128];inputBase=input;unsigned int choices[]={0,1,2,4,6};for(int scenario=0;scenario<5;++scenario){for(int i=0;i<4;++i){expectedInitial[i]=destinations[i];expectedChanged[i]=destinations[i+4];owner.m_mixBufs[i]=expectedInitial[i];}initialChannels=choices[scenario];owner.m_nOutputChannels=initialChannels;count=bad=0;owner.MixFrameDiscreteQuad(input);if(count!=4||bad||owner.m_nOutputChannels!=99){puts("00c58630_TEST FAIL");return 1;}}puts("00c58630_TEST PASS");return 0;}

#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBPARAMETERTRANSLATOR_TRANSLATE
#define FABLE_RETAIL_CFLOATREVERBPARAMETERTRANSLATOR_UPDATEDECAYTIMES
#include "engine/CFloatReverbParameterTranslator.h"
#include "engine/CFloatReverbParameters.h"
#include "engine/CHLRvbParams.h"
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00c780c0.cpp"
#endif
// Use a public test entry in the declaring class to call its real private member.
void CFloatReverbParameterTranslator::Create(CFloatReverbConstants*) {
    extern CFloatReverbParameters output;
    extern CHLRvbParams input;
    UpdateDiffusion(&output,&input);
}
CHLRvbParams::CHLRvbParams() {}
CHLRvbParams input;
CFloatReverbParameters output;
static unsigned reverbDelays, reverbGains;
#ifdef TEST_CALLER
void CFloatReverbParameterTranslator::UpdateReflectionsOutputGain(CFloatReverbParameters*,CHLRvbParams*) { ++reverbDelays; }
void CFloatReverbParameterTranslator::UpdateReverbOutputGain(CFloatReverbParameters*,CHLRvbParams*) { ++reverbGains; }
extern "C" void unexpected() { assert(false); }
#endif
int main() {
    unsigned cases=0;
    CFloatReverbParameterTranslator translator;
    for(int i=-4;i<=36;++i) for(int j=-4;j<=36;++j) for(unsigned flags=0;flags<4;++flags) {
        float diffusion=i/32.0f, density=j/32.0f;
        memset(&output,0x5a,sizeof(output));
        CFloatReverbParameters expected=output;
        reinterpret_cast<unsigned*>(&input)[0]=2*flags;
        reinterpret_cast<float*>(&input)[0x34/4]=diffusion;
        reinterpret_cast<float*>(&input)[0x38/4]=density;
        reverbGains=reverbDelays=0;
#ifdef TEST_CALLER
        translator.Translate(&output,&input);
        bool updated=flags!=0;
        assert(*reinterpret_cast<unsigned*>(&input)==0);
        assert(reverbGains==unsigned(updated) && reverbDelays==unsigned(updated));
#else
        translator.Create(0);
        bool updated=true;
#endif
        if(updated) {
            for(unsigned tap=0;tap<4;++tap) {
                expected.m_ShortReverb.m_aShortRvb[tap].m_afInputGain[0]=(tap%2?-1.0f:1.0f)*diffusion;
                expected.m_ShortReverb.m_aShortRvb[tap].m_afInputGain[1]=(tap==0 || tap==3?-1.0f:1.0f)*(diffusion*density);
            }
            for(unsigned n=0;n<2;++n) {
                expected.m_LongReverb.m_aLongRvb[n].m_fInputGain=(1.0f-diffusion)*(n?0.55f:0.52f);
                expected.m_LongReverb.m_aLongRvb[n].m_fCrossfeedGain=2.0f*diffusion*(1.0f-diffusion);
            }
        }
        assert(!memcmp(&output,&expected,sizeof(output)));++cases;
    }
    printf("%u cases\n",cases);puts("00c780c0_TEST PASS");return 0;
}

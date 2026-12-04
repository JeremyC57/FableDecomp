#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBPARAMETERTRANSLATOR_UPDATEDECAYTIMES
#define FABLE_RETAIL_CFLOATREVERBPARAMETERTRANSLATOR_TRANSLATE
#include "engine/CFloatReverbParameterTranslator.h"
#include "engine/CFloatReverbParameters.h"
#include "engine/CFloatReverbConstants.h"
#include "engine/CHLRvbParams.h"
#include "engine/ReflectionData.h"

extern "C" const ReflectionData sc_DefaultReflectionData[4] = {
    {1,-0.25f,0.625f,11,{0}}, {2,0.375f,2.375f,22,{0}},
    {3,0.875f,6.5f,33,{0}}, {4,-0.75f,3.75f,44,{0}}
};
extern "C" const float sc_fDefaultShortReverbInputDelay[4][2] = {
    {0.00390625f,0.001953125f}, {0.0078125f,0.015625f}, {0,0.03125f}, {0.125f,0.0625f}
};
CHLRvbParams::CHLRvbParams() {}
CFloatReverbConstants::~CFloatReverbConstants() {}
CReverbConstants::~CReverbConstants() {}
// This fixture adapter calls the private production method from its real public class.
void CFloatReverbParameterTranslator::Translate(CFloatReverbParameters* output, CHLRvbParams* input)
{ UpdateReverbDelay(output,input); }
void CFloatReverbParameterTranslator::Create(CFloatReverbConstants* c) { m_pReverbConstants=c; }

static unsigned int roundedDelay(double samples)
{
    float biased = static_cast<float>(samples - 0.5);
    double lo = floor(static_cast<double>(biased));
    long value = static_cast<long>(lo);
    if (biased - lo > 0.5 || (biased - lo == 0.5 && (value & 1)))
        ++value;
    if (value < 0) ++value;
    return static_cast<unsigned int>((value + 3) & ~3);
}

int main()
{
    const unsigned int rates[] = {0,1,127,8000,11025,22050,44100,48000,96000};
    CFloatReverbParameterTranslator translator;
    CFloatReverbConstants constants;
    CHLRvbParams input;
    translator.Create(&constants);
    unsigned int count=0;
    for (unsigned int k=0;k<sizeof(rates)/sizeof(rates[0]);++k) {
        constants.m_uiSamplesPerSecond=rates[k];
        for (int step=0;step<65;++step) {
            const float delay=static_cast<float>(step)/1024.0f;
            memcpy(reinterpret_cast<unsigned char*>(&input)+0x30,&delay,sizeof(delay));
            CFloatReverbParameters actual, expected;
            memset(&expected,0x5a,sizeof(expected)); memcpy(&actual,&expected,sizeof(actual));
            const float scale=delay*20.0f+1.0f;
            for (int i=0;i<4;++i) {
                expected.m_Ref[i].m_fFeedbackGain=sc_DefaultReflectionData[i].fFeedbackGain;
                expected.m_Ref[i].m_uiFeedbackDelay=roundedDelay(static_cast<double>(rates[k])*sc_DefaultReflectionData[i].fMinFeedbackDelay*scale*0.001f);
                for (int j=0;j<2;++j)
                    expected.m_ShortReverb.m_aShortRvb[i].m_auiInputDelay[j]=roundedDelay((static_cast<double>(delay)+sc_fDefaultShortReverbInputDelay[i][j])*rates[k]);
            }
            translator.Translate(&actual,&input);
            if (memcmp(&expected,&actual,sizeof(actual))!=0) { printf("unexpected at %u, %d\n",rates[k],step); return 1; }
            ++count;
        }
    }
    printf("00c77c80_TEST PASS %u parameter blocks\n",count);
    return 0;
}
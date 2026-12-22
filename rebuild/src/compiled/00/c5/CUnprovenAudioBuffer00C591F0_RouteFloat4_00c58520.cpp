// CSalMixer::MixFrameDiscreteQuad(const float* pInput) -- four float planes to four, two or one output planes
// Leaf: ?MixFrameDiscreteQuad@CSalMixer@@QAEXPBM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C58520.
// Identity: called by the landed CDecodedStream::PumpBlock 0x00C546E0 with its four float blocks; GameCODA 2.10 SDK CODAApi.lib defines the symbol. It was a stand-in class name.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALMIXER_DISCRETE_FRAMES
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::MixFrameDiscreteQuad(const float* pInput)
{if(m_nOutputChannels==1){MixFrame(pInput,m_mixBufs[0],0.25f);
    MixFrame(pInput+128,m_mixBufs[0],0.25f);
    MixFrame(pInput+256,m_mixBufs[0],0.25f);
    MixFrame(pInput+384,m_mixBufs[0],0.25f);
    }else if(m_nOutputChannels==2){MixFrame(pInput,m_mixBufs[0],0.5f);
    MixFrame(pInput+128,m_mixBufs[1],0.5f);
    MixFrame(pInput+256,m_mixBufs[0],0.5f);
    MixFrame(pInput+384,m_mixBufs[1],0.5f);
    }else{MixFrame(pInput,m_mixBufs[0]);
    MixFrame(pInput+128,m_mixBufs[1]);
    MixFrame(pInput+256,m_mixBufs[2]);
    MixFrame(pInput+384,m_mixBufs[3]);
    }}

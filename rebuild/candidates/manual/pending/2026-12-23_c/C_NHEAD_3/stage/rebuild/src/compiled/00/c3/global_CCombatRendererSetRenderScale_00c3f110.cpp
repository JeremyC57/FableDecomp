// CSalPlatform::SetSWOutputConfig(COUTPUTCONFIG config) -- take an output configuration for the software mixer (headphones and stereo two channels, quad four, 5.1, 7.1 and all others six, as 5.1); when the number of channels changes, tell the capability record and the mixer and make the buffers of the reverb output and of the output anew
// Leaf: ?SetSWOutputConfig@CSalPlatform@@AAE_NW4COUTPUTCONFIG@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3F110.
// Library: the older GameCODA fork in Fable.exe. The class, its members and the callees are the SDK's (CODAApiDbg.lib, SalPlatform.obj); SDK 2.10 has
//   only the form without argument (0x00C3F710, the caller), so this overload's name is descriptive.
// Callees, all virtual: CSalMixer::Reset (slot 1, through the inline SetOutputChannels), CSalOutput::ReleaseBuffer (slot 5), CreateReverbBuffer (slot 4)
//   and CreateBuffer (slot 3).
// Shape: the 5.1 / 7.1 cases and the default have the same text and the same code (one block at 0x00C3F15F), but Fable.exe's jump table 0x00C3F1E4 has an
//   entry of its own for them: they are written apart.
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALPLATFORM_SW_OUTPUT_FALLBACK
#define FABLE_RETAIL_CSALMIXER_SETOUTPUTCHANNELS
#include "engine/CSalPlatform.h"
#include "engine/CSalMixer.h"
#include "engine/CSalOutputKS.h"   // CSalOutput
#include "engine/CodaCaps.h"       // g_SalCaps 0x0139C988

bool CSalPlatform::SetSWOutputConfig(COUTPUTCONFIG config)
{
    unsigned int nChannels;
    switch (config) {
    case C_OUTPUT_HEADPHONES:
        m_SWOutputConfig = C_OUTPUT_HEADPHONES;
        nChannels = 2;
        break;
    case C_OUTPUT_STEREO:
        m_SWOutputConfig = C_OUTPUT_STEREO;
        nChannels = 2;
        break;
    case C_OUTPUT_QUAD:
        m_SWOutputConfig = C_OUTPUT_QUAD;
        nChannels = 4;
        break;
    case C_OUTPUT_5POINT1:
    case C_OUTPUT_7POINT1:
        m_SWOutputConfig = C_OUTPUT_5POINT1;
        nChannels = 6;
        break;
    default:
        m_SWOutputConfig = C_OUTPUT_5POINT1;
        nChannels = 6;
        break;
    }
    if (m_nSWOutputChannels != nChannels) {
        m_nSWOutputChannels = nChannels;
        g_SalCaps.nSpeakers = nChannels;
        m_pMixer->SetOutputChannels(nChannels);
        m_pOutputStream->ReleaseBuffer();
        if (m_pReverbOutputStream) {
            m_pReverbOutputStream->ReleaseBuffer();
            if (!m_pReverbOutputStream->CreateReverbBuffer(g_SalCaps.SWMixer.nFrameSamples))
                return false;
        }
        return m_pOutputStream->CreateBuffer(nChannels, g_SalCaps.SWMixer.nFrameSamples);
    }
    return true;
}

// CSalPlatform::ProcessOutput() -- finish a frame: tell the hardware layer, show the mixer's 32-bit buffers to the pre-limiter callback, write the channels into the output stream's 16-bit block in speaker order, show that block to the output callback, then the reverb frame into its own stream
// Leaf: ?ProcessOutput@CSalPlatform@@QAEHXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E890, 438 bytes of code and a jump table of 6 entries (0x00C3EA48).
// Name: SDK 2.10 (CODAApi.lib). Caller: CCodaContext::Process 0x00C3D470 (at 0x00C3D5D9), after ReadyToProcess and ProcessXtc.
// Callees, all virtual: CSalHw::ProcessEnd (slot 11), CSalOutput::FrameLock and FrameUnlock (slots 7 and 8), CSalMixer::GetFrame(dest, channel)
//   (slot 10), CSalBaseReverb::GetFrame (slot 7); the two callbacks at +0x1a8 (before the limiter, 0) and +0x1a4 (after it, 1).
// Descriptor: format 32 for the mixer's buffers and 1 for the block, 44100 Hz, channels << 8 as the size.
// Speaker order: the mixer keeps front L/R in channels 0/1, rear L/R in 2/3, centre / LFE in 4/5; a 5.1 block wants FL FR C
//   LFE RL RR, so its six places take the channels 0, 1, 4, 5, 2, 3 (3 and 5 channels write nothing).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALHW_VIRTUALS
#define FABLE_RETAIL_CSALHW_ALL_SLOTS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#include "engine/CSalPlatform.h"
#include "engine/CSalMixer.h"
#include "engine/CSalOpenALReverb.h"
#include "engine/CSalOutputKS.h"
#include "engine/CSalOpenAL.h"
#include "engine/CSalSwBaseVoice.h"                 // _CBUFFERDESC

int CSalPlatform::ProcessOutput()
{
    _CBUFFERDESC desc;
    if (m_pHw)
        m_pHw->ProcessEnd();
    if (!m_pOutputStream)
        return 0;
    if (m_pfnSwMixPreLimiterCallback) {
        desc.ffFormat = 32;
        desc.nChannels = m_nSWOutputChannels;
        desc.nSamplesPerSec = 44100;
        desc.cbSize = m_nSWOutputChannels << 8;
        desc.cbLoopStart = 0;
        desc.cbLoopEnd = 0;
        desc.pvData = m_pMixer->GetMixBufs();
        m_pfnSwMixPreLimiterCallback(&desc, 0);
    }
    short* block = (short*)m_pOutputStream->FrameLock();
    switch (m_nSWOutputChannels) {
    case 6:
        m_pMixer->GetFrame(block, 0);
        m_pMixer->GetFrame(block + 1, 1);
        m_pMixer->GetFrame(block + 2, 4);
        m_pMixer->GetFrame(block + 3, 5);
        m_pMixer->GetFrame(block + 4, 2);
        m_pMixer->GetFrame(block + 5, 3);
        break;
    case 4:
        m_pMixer->GetFrame(block, 0);
        m_pMixer->GetFrame(block + 1, 1);
        m_pMixer->GetFrame(block + 2, 2);
        m_pMixer->GetFrame(block + 3, 3);
        break;
    case 2:
        m_pMixer->GetFrame(block, 0);
        m_pMixer->GetFrame(block + 1, 1);
        break;
    case 1:
        m_pMixer->GetFrame(block, 0);
        break;
    }
    if (m_pfnSwMixOutputCallback) {
        desc.ffFormat = 1;
        desc.nChannels = m_nSWOutputChannels;
        desc.nSamplesPerSec = 44100;
        desc.cbSize = m_nSWOutputChannels << 8;
        desc.cbLoopStart = 0;
        desc.cbLoopEnd = 0;
        desc.pvData = block;
        m_pfnSwMixOutputCallback(&desc, 1);
    }
    m_pOutputStream->FrameUnlock(block);
    if (m_pReverbOutputStream && m_pReverb) {
        short* reverb = (short*)m_pReverbOutputStream->FrameLock();
        m_pReverb->GetFrame(reverb);
        m_pReverbOutputStream->FrameUnlock(reverb);
    }
    return 0;
}

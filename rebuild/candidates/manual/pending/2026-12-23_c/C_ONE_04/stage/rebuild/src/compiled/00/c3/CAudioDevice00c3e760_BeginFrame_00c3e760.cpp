// CSalPlatform::ReadyToProcess() -- true when the output stream (and the reverb output stream, when there is one) can take a frame: then the mixer's buffers and the reverb input are cleared. Without an output stream every second call answers true. The hardware layer is told that the frame starts.
// Leaf: ?ReadyToProcess@CSalPlatform@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E760, 156 bytes (+ int3 padding), bool result.
// Name: SDK 2.10 (CODAApi.lib). Caller: CCodaContext::Process 0x00C3D470, which goes on with ProcessXtc 0x00C3E800 and ProcessOutput 0x00C3E890.
// Callees, all virtual: CSalOutput::FrameIsReady (slot 6), CSalMixer::MixFrameClear (slot 2), CSalHw::ProcessStart (slot 10).
// Shape: `active = active && ..FrameIsReady()` and then `if (active)` give the arms `mov [g],1 ; jmp` and `xor al,al ; mov [g],al ; ret`.
//   The flag is a file static (its address is never taken), so the +0x184 load stands above its store. The reverb's Clear is an inline
//   member: on its own `this` the load of +0x21c rises above the byte store at +8.
#include <string.h>

#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALHW_VIRTUALS
#define FABLE_RETAIL_CSALHW_ALL_SLOTS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#define FABLE_RETAIL_CSALBASEREVERB_DISCRETE_MIX
#define FABLE_RETAIL_CSALBASEREVERB_CLEAR_ONE
#include "engine/CSalPlatform.h"
#include "engine/CSalMixer.h"
#include "engine/CSalOpenALReverb.h"
#include "engine/CSalOutputKS.h"
#include "engine/CSalOpenAL.h"

static bool s_audioActive_0143bc14;             // 0x0143BC14 (file static: its address is never taken)

bool CSalPlatform::ReadyToProcess()
{
    if (m_pOutputStream) {
        s_audioActive_0143bc14 = m_pOutputStream->FrameIsReady();
        if (m_pReverbOutputStream)
            s_audioActive_0143bc14 = s_audioActive_0143bc14 && m_pReverbOutputStream->FrameIsReady();
        if (s_audioActive_0143bc14) {
            m_pMixer->MixFrameClear();
            if (m_pReverb)
                m_pReverb->Clear();
        }
    } else
        s_audioActive_0143bc14 = !s_audioActive_0143bc14;
    if (s_audioActive_0143bc14 && m_pHw)
        m_pHw->ProcessStart();
    return s_audioActive_0143bc14;
}

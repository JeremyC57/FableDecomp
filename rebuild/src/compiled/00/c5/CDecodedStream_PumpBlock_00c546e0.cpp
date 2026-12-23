// CSalSwReverb::Process() -- run the mixed input through the reverb engine and add its four channels to the system mixer
// Leaf: ?Process@CSalSwReverb@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C546E0, 152 bytes, thiscall, frame aligned to 16; slot 6 of the class table 0x012B89C8.
// Name: GameCODA SDK 2.10 CODAApi.lib SalSwReverb.obj defines the symbol, in the same slot (one source, descriptive line).
// Callees: salFrameIntToFloatInplace 0x00C6B5D0, CFloatReverbEngine::Process 0x00C6AF50, CSalMixer::MixFrameDiscreteQuad 0x00C58520.
// Members: as the SDK, but for the mix buffer (+0x21C) and the input flag (+0x08), which retail has in CSalBaseReverb.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBENGINE_LIFETIME
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CTOR
#define FABLE_RETAIL_CHLRVBPARAMS_SETLEVEL_INLINE
#define FABLE_RETAIL_CSALSWREVERB_MEMBERS
#define FABLE_RETAIL_CSALBASEREVERB_DISCRETE_MIX
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALMIXER_DISCRETE_FRAMES
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
#include "engine/CSalSwReverb.h"
extern "C" void* __cdecl memset(void* dest, int value, unsigned int count);
#pragma intrinsic(memset)

extern "C" void __cdecl salFrameIntToFloatInplace(float* block);   // 0x00C6B5D0

void CSalSwReverb::Process()
{
    __declspec(align(16)) float samples[4][128];
    float* channels[4] = { samples[0], samples[1], samples[2], samples[3] };
    if (m_bInputValid)
        salFrameIntToFloatInplace((float*)m_pMixBuffer);
    memset(samples, 0, sizeof(samples));
    if (m_reverbEngine.Process(m_pMixBuffer, m_bInputValid, (void**)channels, 128))
        m_pSystemMixer->MixFrameDiscreteQuad(samples[0]);
}

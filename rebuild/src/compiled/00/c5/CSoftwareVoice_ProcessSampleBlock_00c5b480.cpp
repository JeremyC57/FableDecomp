// CSalSwBaseVoice::ProcessSamples(CCodaSource* pSource, bool bPlaying, unsigned int nSamples) -- produce one block of the voice into the
//   shared planar process buffer: per channel, the carried-over history plus the frames read from the play buffer (through the source's
//   read hook when it has one) or silence, then either the sample-rate converter or a straight copy; unread frames carry to the next block
// Leaf: ?ProcessSamples@CSalSwBaseVoice@@AAEIPAVCCodaSource@@_NI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5B480, thiscall, `ret 0Ch`; called by B's 0x00C5B7C0 (Update).
// Name: GameCODA 2.10 SDK symbol (CODAApi.lib Release SalSwBaseVoice.obj, private; SDK Update calls it). One source: descriptive_names
//   basis one-source:gamecoda-sdk. Was the stand-in CSoftwareVoice::ProcessSampleBlock (NFB4 voice0, 2026-12-08, ruling R-NFB2-1 check).
// Model: `this` is engine/CSalSwBaseVoice.h (existing opt-ins; FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23 for the six-channel history):
//   m_pcBuffer +0x0C, m_BufferDesc +0x58 (copied into the landed 7-word SBufferDesc the source hook takes), m_PlayBuffer +0xB4,
//   m_asHistory +0x124, m_nHistorySamples +0x1E4, m_uiSrcRate +0x1E8, m_uiSrcCount +0x1EC (the source-frame count is read
//   through the landed row's SResampler view so the step / count are reloaded as retail does); slot 23 (+0x5C) is the virtual ConvertFormat.
// Data: the two scratch buffers 0x0143BF68 / 0x0143BF88 are the class's statics CSalSwBaseVoice::m_ProcessBuffer (private) and
//   m_FormatBuffer (protected), defined by the static rows 0x01224BE0 / 0x01224C00 (run stat), read through engine/CSalSwBuffer.h's inline
//   accessors and its SDK methods Add 0x00C5CF00 / Remove 0x00C5CF20 / ZeroChannel 0x00C5CFD0 / Invalidate 0x00C5CEA0.
//   (NFB22 flipa, step 03 of the SalSw wave, R-NFB2-2: were the stand-in globals g_mixRing / g_monoRing.)
// Callees still on landed stand-in spellings, until their own cuts land: the converter ?Resample@CSoftwareVoice@@QAEXPAVCAudioRingBuffer@@0KK@Z
//   0x00C5B030 (called on `this` through its landed CSoftwareVoice declaration, the statics passed through a pointer cast) and the
//   source's stand-in CAudioObject (read hook +0xE4 / +0xE8).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalSwBaseVoice.h"
#include <string.h>

class CSoundBuffer;
struct SBufferDesc {                                    // 7 words (see 0x00C5A2E0)
    unsigned long  m_state;                             // +0x00 1 = 16-bit PCM, 2 = 8-bit PCM
    unsigned long  m_numChannels;                       // +0x04
    unsigned long  m_sampleRate;                        // +0x08
    unsigned long  m_dataBytes;                         // +0x0c
    unsigned long  m_playOffset;                        // +0x10
    unsigned long  m_prefetchBytes;                     // +0x14
    unsigned char* m_pSource;                           // +0x18
};
class CAudioObject;
typedef void (__stdcall* PFN_SOURCEHOOK)(CAudioObject* sound, CSoundBuffer* buffer, SBufferDesc* desc,
                                         const unsigned char** data);
class CAudioObject {
public:
    unsigned char  _pad00[0xe4];
    PFN_SOURCEHOOK m_pfnSourceHook;                     // +0xe4
    unsigned long  m_sourceHookBytes;                   // +0xe8
};
class CAudioRingBuffer;                                 // landed stand-in spelling of CSalSwBuffer in the converter's signature (0x00C5B030)

struct SResampler {                                     // landed row's view of the converter pair (m_uiSrcRate +0x1E8, m_uiSrcCount +0x1EC)
    unsigned long m_step;                               // +0x00 resampling step, 20.12 fixed point
    unsigned long m_phase;                              // +0x04 resampling phase (fraction)
    unsigned long SourceFrames(unsigned long frames) const { return ((m_step * frames + m_phase) >> 12) + 2; }
};
class CSoftwareVoice {                                  // landed stand-in self of this class (vtable 0x012B5C60), the converter only
public:
    void Resample(CAudioRingBuffer* out, CAudioRingBuffer* in, unsigned long frames, unsigned long channel);   // 0x00C5B030
};

unsigned int CSalSwBaseVoice::ProcessSamples(CCodaSource* pSource, bool playing, unsigned int frames)
{
    CAudioObject* sound = reinterpret_cast<CAudioObject*>(pSource);
    unsigned long step = m_uiSrcRate;
    bool resampling = step != 0x1000 || m_uiSrcCount != 0;
    unsigned long phase = m_uiSrcCount;
    unsigned long needed = frames;
    if (!playing)
        needed = m_nHistorySamples;
    if (resampling) {
        needed = reinterpret_cast<const SResampler*>(&m_uiSrcRate)->SourceFrames(needed);
        if (needed > m_FormatBuffer.GetNumObjects())
            needed = m_FormatBuffer.GetNumObjects();
    }
    if (playing && needed > m_nHistorySamples + m_PlayBuffer.GetNumValid())
        needed = m_nHistorySamples + m_PlayBuffer.GetNumValid();
    unsigned long carried = 0;
    const unsigned char* data;
    if (playing) {
        PFN_SOURCEHOOK hook = sound->m_pfnSourceHook;
        if (hook) {
            SBufferDesc desc = *reinterpret_cast<const SBufferDesc*>(&m_BufferDesc);
            desc.m_pSource = (unsigned char*)m_PlayBuffer.GetReadBuffer();
            desc.m_dataBytes += (unsigned char*)m_BufferDesc.pvData - desc.m_pSource;
            unsigned long limit = sound->m_sourceHookBytes;
            if (desc.m_dataBytes > limit) {
                desc.m_dataBytes = limit;
                if (needed > limit / m_PlayBuffer.GetObjectSize() + m_nHistorySamples)
                    needed = limit / m_PlayBuffer.GetObjectSize() + m_nHistorySamples;
            }
            const unsigned char* hooked;
            hook(sound, (CSoundBuffer*)m_pcBuffer, &desc, &hooked);
            data = hooked;
        } else
            data = (unsigned char*)m_PlayBuffer.GetReadBuffer();
    } else
        data = 0;
    for (unsigned long channel = 0; channel < m_BufferDesc.nChannels; ++channel) {
        if (m_nHistorySamples) {
            memcpy(m_FormatBuffer.GetBuffer(), m_asHistory[channel], m_nHistorySamples * 2);
            m_FormatBuffer.Add(m_nHistorySamples);
        }
        if (needed > m_nHistorySamples) {
            if (playing)
                ConvertFormat(m_PlayBuffer, data, needed - m_nHistorySamples, channel);
            else {
                m_FormatBuffer.ZeroChannel(0, needed - m_nHistorySamples);
                m_FormatBuffer.Add(needed - m_nHistorySamples);
            }
        }
        if (needed > m_FormatBuffer.GetNumValid())
            needed = m_FormatBuffer.GetNumValid();
        if (resampling) {
            m_uiSrcCount = phase;
            m_uiSrcRate = step;
            unsigned long most = (((needed - 1) << 12) - phase) / step;
            if (most < frames)
                frames = most;
            reinterpret_cast<CSoftwareVoice*>(this)->Resample(reinterpret_cast<CAudioRingBuffer*>(&m_ProcessBuffer),
                                                              reinterpret_cast<CAudioRingBuffer*>(&m_FormatBuffer), frames, channel);
        } else {
            unsigned char* dst = (unsigned char*)m_ProcessBuffer.GetWriteBuffer()
                               + m_ProcessBuffer.GetNumObjects() * channel * 2;
            if (frames > needed)
                frames = needed;
            memcpy(dst, m_FormatBuffer.GetReadBuffer(), m_FormatBuffer.GetObjectSize() * frames);
            m_FormatBuffer.Remove(frames);
        }
        unsigned long left = m_FormatBuffer.GetNumValid();
        if (!m_FormatBuffer.GetBuffer() || left) {
            if (playing) {
                memcpy(m_asHistory[channel], m_FormatBuffer.GetReadBuffer(), left * 2);
                carried = left;
            }
            m_FormatBuffer.Invalidate();
        }
    }
    m_nHistorySamples = carried;
    m_ProcessBuffer.Add(frames);
    return frames;
}
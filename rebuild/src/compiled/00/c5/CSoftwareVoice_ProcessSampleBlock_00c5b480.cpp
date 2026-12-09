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
// Callees / data kept on today's landed spellings (voice0: no alias line, no table change until the SalSw respell wave lands): the two
//   statics 0x0143BF68 / 0x0143BF88 are the landed stand-in globals g_mixRing / g_monoRing (= SDK m_ProcessBuffer / m_FormatBuffer) with
//   their stand-in CAudioRingBuffer methods (Flush 0x00C5CEA0, CommitWrite 0x00C5CF00, CommitRead 0x00C5CF20, ClearChannel 0x00C5CFD0),
//   the converter is the landed stand-in self ?Resample@CSoftwareVoice@@QAEXPAVCAudioRingBuffer@@0KK@Z 0x00C5B030 (called on `this`
//   through its landed CSoftwareVoice declaration), and the source is the landed stand-in CAudioObject (read hook +0xE4 / +0xE8). Every
//   declaration below is copied unchanged from the landed row 0x00C5B480 (CSoftwareVoice_ProcessSampleBlock_00c5b480.cpp); they respell
//   to the SDK spellings with the wave (CLOSURE.tsv).
// Binder port (NFB19 bufdef, PRIORITY nfb6, R-NFB4-2): the calls to the buffer definers 0x00C5CF00 / 0x00C5CF20 / 0x00C5CFD0 / 0x00C5CEA0
//   are spelt with their GameCODA SDK 2.10 selves on engine/CSalSwBuffer.h (Add / Remove / ZeroChannel / Invalidate), through a cast of the
//   stand-in ring (same layout: vptr, data +4, objects +8, object size +0xC, channels +0x10, read +0x14, write +0x18, valid +0x1C). The
//   self and every other callee / global keep their landed stand-in spellings until their own cut lands.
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
class CAudioRingBuffer {                                // vtable 0x012B8FC4
public:
    virtual ~CAudioRingBuffer();
    unsigned char* m_pData;                             // +0x04
    unsigned long  m_capacity;                          // +0x08 frames
    unsigned long  m_frameBytes;                        // +0x0c
    unsigned long  m_channels;                          // +0x10
    unsigned long  m_readPos;                           // +0x14
    unsigned long  m_writePos;                          // +0x18
    unsigned long  m_queued;                            // +0x1c
    unsigned char* ReadPointer() const { return m_pData + m_readPos * m_frameBytes; }
};
extern CAudioRingBuffer g_mixRing;                      // 0x0143BF68 planar 16-bit mix ring
extern CAudioRingBuffer g_monoRing;                     // 0x0143BF88 mono scratch ring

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
        if (needed > g_monoRing.m_capacity)
            needed = g_monoRing.m_capacity;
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
            memcpy(g_monoRing.m_pData, m_asHistory[channel], m_nHistorySamples * 2);
            reinterpret_cast<CSalSwBuffer&>(g_monoRing).Add(m_nHistorySamples);
        }
        if (needed > m_nHistorySamples) {
            if (playing)
                ConvertFormat(m_PlayBuffer, data, needed - m_nHistorySamples, channel);
            else {
                reinterpret_cast<CSalSwBuffer&>(g_monoRing).ZeroChannel(0, needed - m_nHistorySamples);
                reinterpret_cast<CSalSwBuffer&>(g_monoRing).Add(needed - m_nHistorySamples);
            }
        }
        if (needed > g_monoRing.m_queued)
            needed = g_monoRing.m_queued;
        if (resampling) {
            m_uiSrcCount = phase;
            m_uiSrcRate = step;
            unsigned long most = (((needed - 1) << 12) - phase) / step;
            if (most < frames)
                frames = most;
            reinterpret_cast<CSoftwareVoice*>(this)->Resample(&g_mixRing, &g_monoRing, frames, channel);
        } else {
            unsigned char* dst = g_mixRing.m_pData + g_mixRing.m_writePos * g_mixRing.m_frameBytes
                               + g_mixRing.m_capacity * channel * 2;
            if (frames > needed)
                frames = needed;
            memcpy(dst, g_monoRing.ReadPointer(), g_monoRing.m_frameBytes * frames);
            reinterpret_cast<CSalSwBuffer&>(g_monoRing).Remove(frames);
        }
        unsigned long left = g_monoRing.m_queued;
        if (!g_monoRing.m_pData || left) {
            if (playing) {
                memcpy(m_asHistory[channel], g_monoRing.ReadPointer(), left * 2);
                carried = left;
            }
            reinterpret_cast<CSalSwBuffer&>(g_monoRing).Invalidate();
        }
    }
    m_nHistorySamples = carried;
    reinterpret_cast<CSalSwBuffer&>(g_mixRing).Add(frames);
    return frames;
}
// CSalSwBaseVoice::ProcessSilence(unsigned int nSamples) -- write nSamples samples of silence for every channel of the voice into the
//   shared planar 16-bit process buffer at its write cursor, commit them, and restart the sample-rate converter count
// Leaf: ?ProcessSilence@CSalSwBaseVoice@@AAEXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5AF50, 108 bytes (+ int3 padding), thiscall, `ret 4`.
// Name: GameCODA 2.10 SDK symbol (CODAApi.lib Release SalSwBaseVoice.obj, private, NODUPLICATES COMDAT of 108 bytes = retail length;
//   B's 0x00C5B7C0 = SDK Update calls it at +0x278 / +0x291). One source: descriptive_names basis one-source:gamecoda-sdk.
//   Was the stand-in CSoftwareVoice::ClearMix (NFB4 voice0, 2026-12-08: the early-unblock form of ruling R-NFB2-1).
// Model: `this` is engine/CSalSwBaseVoice.h (existing opt-ins; FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23 for the six-channel history,
//   so m_uiSrcCount sits at retail's +0x1EC); the channel count is m_BufferDesc.nChannels (+0x5C).
// Callees / data, kept on today's landed spellings (voice0: no alias line, no table change until the SalSw respell wave lands):
//   the process buffer at 0x0143BF68 is the landed stand-in global g_mixRing (= the SDK's private static m_ProcessBuffer) and its Add is
//   the landed stand-in CAudioRingBuffer::CommitWrite 0x00C5CF00; the CAudioRingBuffer declaration below is copied from the landed
//   row 0x00C5AF50 (CSoftwareVoice_ClearMix_00c5af50.cpp) unchanged. Both respell to the SDK spellings with the wave (CLOSURE.tsv).
// Shape (kept from the landed row): the channel start is `pData + writePos * frameBytes` (frame-bytes-then-cursor loads); each channel
//   is an inline /Oi memset (`rep stosd` + `rep stosb`), the next channel `capacity` shorts on.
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

class CAudioRingBuffer {                                // landed stand-in of CSalSwBuffer (vtable 0x012B8FC4), as 0x00C5AF50 declares it
public:
    virtual ~CAudioRingBuffer();
    unsigned char* m_pData;                             // +0x04
    unsigned long  m_capacity;                          // +0x08 frames
    unsigned long  m_frameBytes;                        // +0x0c
    unsigned long  m_channels;                          // +0x10
    unsigned long  m_readPos;                           // +0x14
    unsigned long  m_writePos;                          // +0x18
    unsigned long  m_queued;                            // +0x1c
    void SetCapacity(unsigned long bytes, bool keepQueued);   // 0x00C5CE60
    unsigned char* ReadPointer() const { return m_pData + m_readPos * m_frameBytes; }
};
extern CAudioRingBuffer g_mixRing;                      // 0x0143BF68 (the planar 16-bit mix ring)

void CSalSwBaseVoice::ProcessSilence(unsigned int nSamples)
{
    short* psData = (short*)(g_mixRing.m_pData + g_mixRing.m_writePos * g_mixRing.m_frameBytes);
    for (unsigned int nChannel = 0; nChannel < m_BufferDesc.nChannels; ++nChannel) {
        memset(psData, 0, nSamples * sizeof(short));
        psData += g_mixRing.m_capacity;
    }
    reinterpret_cast<CSalSwBuffer&>(g_mixRing).Add(nSamples);
    m_uiSrcCount = 0;
}

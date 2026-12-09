// CSalSwBaseVoice::SetNextPlayBuffer(CCodaSource* pSource) -- once the play buffer (+0xB4) has drained, move the voice on to the source's
//   next buffer: a single-buffer source (+0x78) restarts when looping or releases the play buffer; a queued source re-feeds a looping
//   streamed slot, else advances the queue, reports it, and hands the voice the new slot at its due time, or releases the play buffer
// Leaf: ?SetNextPlayBuffer@CSalSwBaseVoice@@AAEXPAVCCodaSource@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5B300, thiscall, `ret 4`; called twice (0x00C5BA05, 0x00C5BC32) by B's 0x00C5B7C0 (Update).
// Name: GameCODA 2.10 SDK symbol (CODAApi.lib Release SalSwBaseVoice.obj, private; SDK Update calls it). One source: descriptive_names
//   basis one-source:gamecoda-sdk. Was the stand-in CSoftwareVoice::AdvanceBuffer (NFB4 voice0, 2026-12-08, ruling R-NFB2-1 check).
// Model: `this` is engine/CSalSwBaseVoice.h (existing opt-ins; FABLE_RETAIL_CSALSW3D_CALCPARAMS declares CSalSwBuffer::Release, as in the landed row): m_pcBuffer +0x0C, m_rtBufferPlay +0x10, m_PlayBuffer +0xB4 (CSalSwBuffer:
//   the two data tests are its SDK inlines IsCreated / IsEmpty, the clear is ?Release@CSalSwBuffer@@QAEXXZ 0x00C5CE40), and slot 18
//   (+0x48) is the virtual SetPlayBuffer.
// Callees kept on today's landed spellings (voice0: no alias line, no table change until the SalSw respell wave lands): the source is
//   the landed stand-in CAudioObject (+0x10 flags, CircularQueue +0x54, single buffer +0x78; ReportQueueInfo 0x00C432F0), its queue the
//   stand-in CircularQueue (DequeueNext 0x00C44320, GetCurrentEntry 0x00C35D10) and the buffer the stand-in CSoundBuffer (GetDesc
//   0x00C3C4A0). These declarations are copied unchanged from the landed row 0x00C5B300 (CSoftwareVoice_AdvanceBuffer_00c5b300.cpp);
//   they respell to the SDK spellings (CCodaSource / CCodaBufferQueue / CSalBuffer) with the wave (CLOSURE.tsv).
// Binder port (NFB19 queue, PRIORITY nfb6, R-NFB4-2): the calls to the queue / source definers 0x00C44320 / 0x00C35D10 / 0x00C432F0 are
//   spelt with their GameCODA SDK 2.10 selves (CCodaBufferQueue::Advance / GetPlayBuffer on engine/CCodaBufferQueue.h, CCodaSource::QueueCallback
//   on engine/CCodaSource.h), through a cast of the stand-in queue / sound (the same objects: queue = source +0x54). The self and every
//   other callee keep their landed stand-in spellings until their own cut lands.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CCODABUFFERQUEUE_GETPLAYBUFFER
#include "engine/CSalSwBaseVoice.h"
#include "engine/CCodaSource.h"                     // binder port: CCodaSource::QueueCallback / CCodaBufferQueue (engine/CCodaBufferQueue.h)

class CSoundBuffer;
struct SBufferDesc {
    unsigned long  m_state;                             // +0x00
    unsigned long  m_numChannels;                       // +0x04
    unsigned long  m_sampleRate;                        // +0x08
    unsigned long  m_dataBytes;                         // +0x0c
    unsigned long  m_playOffset;                        // +0x10
    unsigned long  m_prefetchBytes;                     // +0x14
    unsigned char* m_pSource;                           // +0x18
};
class CSoundBuffer {
public:
    const SBufferDesc* GetDesc() const;                 // 0x00C3C4A0
};
class CircularQueue {                                   // the source's buffer queue (+0x54)
public:
    CSoundBuffer**    m_items;                          // +0x00
    unsigned __int64* m_times;                          // +0x04
    unsigned long     m_capacity;                       // +0x08
    unsigned long     m_head;                           // +0x0c
    unsigned long     m_tail;                           // +0x10
    CSoundBuffer*     m_lastItem;                       // +0x14
    unsigned long     m_stats[3];                       // +0x18
    bool IsEmpty() const { return m_capacity != 0 && m_stats[0] == 0; }
};
class CAudioObject {                                    // landed stand-in of CCodaSource
public:
    unsigned char  _pad00[0x10];
    unsigned long  m_flags;                             // +0x10 (bit 8: loop)
    unsigned char  _pad14[0x54 - 0x14];
    CircularQueue  m_queue;                             // +0x54
    CSoundBuffer*  m_pBuffer;                           // +0x78
    bool IsLooping() const { return (m_flags >> 8) & 1; }
};

void CSalSwBaseVoice::SetNextPlayBuffer(CCodaSource* pSource)
{
    CAudioObject* sound = reinterpret_cast<CAudioObject*>(pSource);
    if (!m_PlayBuffer.IsCreated())
        return;
    if (!m_PlayBuffer.IsEmpty())
        return;
    if (sound->m_pBuffer != 0) {
        if (sound->IsLooping()) {
            SetPlayBuffer(*reinterpret_cast<const CSalBuffer*>(sound->m_pBuffer), 1);
            return;
        }
        m_PlayBuffer.Release();
        m_pcBuffer = 0;
        return;
    }
    CircularQueue& queue = sound->m_queue;
    CSoundBuffer* entry = queue.m_capacity ? queue.m_items[queue.m_tail] : 0;
    if (sound->IsLooping() && entry->GetDesc()->m_prefetchBytes != 0) {
        SetPlayBuffer(*reinterpret_cast<const CSalBuffer*>(entry), (sound->m_flags >> 8) & 1);
        return;
    }
    reinterpret_cast<CCodaBufferQueue&>(queue).Advance();
    reinterpret_cast<CCodaSource*>(sound)->QueueCallback();
    if (!queue.IsEmpty() && queue.m_items[queue.m_tail] != 0 && (queue.m_tail != 0 || sound->IsLooping())) {
        m_rtBufferPlay = queue.m_times[queue.m_tail];
        SetPlayBuffer(*reinterpret_cast<CCodaBufferQueue&>(queue).GetPlayBuffer(), (sound->m_flags >> 8) & 1);
        return;
    }
    m_PlayBuffer.Release();
    m_pcBuffer = 0;
}

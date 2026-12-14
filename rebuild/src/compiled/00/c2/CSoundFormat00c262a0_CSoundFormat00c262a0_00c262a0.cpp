// CStreamBuffer::CStreamBuffer() -- default sound-format record: one channel, 44100 Hz, no buffer, index -1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C262A0, length 52 bytes (+ int3 padding).
// Callees: none.
// Shape: a non-polymorphic 0x2c-byte record initialised through one zero register: pointer 0, long -1, long 0,
// three bool flags (+0x14, +0x16, +0x17 -- +0x15 and +0x0c..+0x13 are left alone), three zero dwords, an
// unsigned short channel count of 1, an unsigned short 0 and the 44100 (0xAC44) sample rate. `mov eax,ecx`
// first: the constructor returns `this`. The manifest label "CAnimationSet::CAnimationSet" is propagated
// (the real CAnimationSet constructor is @ 0x005DD2E0); the class is named by its address and content.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c262a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CStreamBuffer@@QAE@XZ
// Flags: /O2 /Oy /W3
// Descriptive: libpk event playback. See PROOF.md.
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_BLOCKS_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_EVENT_ATTACH_SAMPLE_PASS33
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CSoundEventManager.h"
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_events)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,WaitingForData)==0x108);
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CCustomDriver.h"
#include "libpk/CStreamBuffer.h"
FABLE_STATIC_ASSERT(offsetof(CStreamCompletionHandler,Owner)==4);
FABLE_STATIC_ASSERT(offsetof(CStreamBuffer,LoadSuccess)==0x16);
FABLE_STATIC_ASSERT(offsetof(CSample,m_state)==0x1c);
FABLE_STATIC_ASSERT(offsetof(CStreamBuffer,m_state)==0x14);
FABLE_STATIC_ASSERT(offsetof(CStreamBuffer,m_format)==0x18);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,CachedBuffers)==0x258);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,LoadingBuffers)==0x2e8);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,UseStamp)==0x330);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,Pool)==0x334);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,CachedBuffers)==0x258);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,WaitingForPlayer)==0x138);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,WaitingForMemory)==0x168);

CStreamBuffer::CStreamBuffer()
    : m_pSample(0), m_handle(-1), m_dataSize(0), m_state(0), LoadSuccess(0), Unrecovered17(0)
{
    m_format.m_length = 0;
    m_format.m_loopStart = 0;
    m_format.m_loopEnd = 0;
    m_format.m_channels = 1;
    m_format.m_codec = 0;
    m_format.m_sampleRate = 44100;
}

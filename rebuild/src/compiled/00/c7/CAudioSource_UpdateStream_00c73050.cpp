// CSalOpenALVoice::Update(CCodaSource* pSource, CREFTIME rtTime) -- per-tick update of a playing OpenAL voice (vftable slot 9).
// Leaf: ?Update@CSalOpenALVoice@@UAEIPAVCCodaSource@@_J@Z
// Flags: /d2inlT145
// Inline-budget: /d2inlT145 (smallest) -- retail expands the platform's SourcePlay / GetSourcei / SourceUnqueueBuffers and both
//   is-playing tests inline (0x00C73080, 0x00C730FC, 0x00C7315F, 0x00C73220, 0x00C73295) but calls the out-of-line SourcePlay 0x00C575F0
//   at the last site (0x00C73283). Window measured on the landed row: T145..T250 match (T144 and below: the is-playing test out of line,
//   600 v 672; T270 and above: the last SourcePlay expanded, 720 v 672).
// Inferred: named resolved address -- the SourceUnqueueBuffers resolver keeps the resolved entry point in a named `void* proc` before
//   the member store (kept verbatim from the landed row; without it DIFFER(672v672), 3 lines of register colouring).
// Behaviour: recalculate the parameters; (re)start the AL source for source types 1 / 0x10; when a stop is pending (m_ffParams bit 0x80)
//   and due (m_rtStop <= rtTime), Stop(0) and return 8; for a source with a buffer queue, unqueue every processed AL buffer (advancing
//   the queue and running the source's queue callback), stop (m_pcBuffer = 0, return 0) when the queue is empty, its play buffer is
//   null, or it wrapped on a non-looping source, else track the play buffer, queue the next buffer (0 when that fails) and restart a
//   stalled AL source with buffers queued (2); a queueless source returns 2 while its AL source plays, else stops (0).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C73050, 672 bytes, thiscall, ret 0Ch (the 64-bit time by value). Slot 9 of the OpenAL voice
//   vftables 0x012BEE40 (??_7CSalOpenALVoice), 0x012B8CC8 (??_7CSalOpenAL3DVoice) and 0x012B8D48 (??_7CSalOpenAL2DVoice).
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?Update@CSalOpenALVoice@@UAEIPAVCCodaSource@@_J@Z: the same
//   instruction sequence as retail (672 bytes both, 225 / 225 instructions, 0 structural differences, 9 layout-only differences:
//   member and vftable displacements; R-NFB23-1), at the Update slot of the SDK's ??_7CSalOpenALVoice. No PDB set names it. (The
//   "672 v 729 bytes, 22 structural" figure in NFB28's notes was a measuring error: no int3 padding follows this row, so the compare
//   ran on into 0x00C732F0; F-NFB29-1.) Was the stand-in ?UpdateStream@CAudioSource@@UAEJPAVCAudioObject@@_J@Z on a row-local voice
//   class (NFB29 run update).
// Callees: virtual Stop (slot 11, 0x00C727B0); ?Advance@CCodaBufferQueue@@QAEIXZ 0x00C44320 and ?QueueCallback@CCodaSource@@QAEXXZ
//   0x00C432F0 (SDK selves, NFB19); the platform object 0x0143BDB0 under its landed stand-in spellings through the row-local
//   CAudioContext model (GetProcAddress 0x00C4D740, SourcePlay 0x00C575F0; ends with the platform class cut F-NFB28-1); and the two
//   non-virtual members of this voice class still landed under stand-in spellings, through the row-local binder CAudioSource:
//   ?ApplySound@CAudioSource@@QAEXPAVCAudioObject@@_J@Z 0x00C72E00 and ?QueueNextBuffer@CAudioSource@@QAEJPAVCircularQueue@@_J_N@Z
//   0x00C72C40 (D-NFB29-1; the SDK body calls CalcParams and UpdateQueue at these two sites). No callee spelling changes in this run.
// Shape: `(unsigned char)(m_ffParams >> 7) & 1` is retail's `shr eax,7 ; test al,1` (0x00C730C1; without the cast DIFFER(669v672)).
// Model: engine/CSalOpenALVoice.h for the self (existing opt-in FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES; m_pcBuffer +0x0C, m_rtStop
//   +0x18, m_ffParams +0x2C, m_uiVoice +0x58, m_nQueued +0x60). The source and its queue keep the landed row-local layouts
//   (CAudioObject / CircularQueue: the stand-in parameter types of the two binder callees).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODABUFFERQUEUE_GETPLAYBUFFER
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_CTOR
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#include "engine/CSalOpenALVoice.h"
#include "engine/CCodaSource.h"
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* module, const char* name);   // IAT 0x0143FE44
typedef void (__cdecl* PFN_alSourcePlay)(unsigned long source);
typedef void (__cdecl* PFN_alGetSourcei)(unsigned long source, long param, long* value);
typedef void (__cdecl* PFN_alSourceUnqueueBuffers)(unsigned long source, long count, unsigned long* buffers);

struct CAudioContext {
    void*          __vftable;
    void*          Module;                               // +0x04 (0x0143BDB4)
    unsigned char  _pad08[0x60];
    PFN_alGetSourcei pfnGetSourcei;                      // +0x68 (0x0143BE18) "alGetSourcei" @ 0x012B8E64
    PFN_alSourcePlay pfnSourcePlay;                      // +0x6c (0x0143BE1C) "alSourcePlay" @ 0x012B8E74
    unsigned char  _pad70[0x20];
    PFN_alSourceUnqueueBuffers pfnSourceUnqueueBuffers;  // +0x90 (0x0143BE40) "alSourceUnqueueBuffers" @ 0x012B8EAC
    unsigned char  _pad94[0x70];
    bool           UseALGetProcAddress;                  // +0x104 (0x0143BEB4)
    void* GetProcAddress(const char* name);              // 0x00C4D740
    void SourcePlay(unsigned long source)                // out of line 0x00C575F0
    {
        if (!pfnSourcePlay)
            pfnSourcePlay = (PFN_alSourcePlay)(UseALGetProcAddress ? GetProcAddress("alSourcePlay") : ::GetProcAddress(Module, "alSourcePlay"));
        pfnSourcePlay(source);
    }
    void GetSourcei(unsigned long source, long param, long* value)
    {
        if (!pfnGetSourcei)
            pfnGetSourcei = (PFN_alGetSourcei)(UseALGetProcAddress ? GetProcAddress("alGetSourcei") : ::GetProcAddress(Module, "alGetSourcei"));
        pfnGetSourcei(source, param, value);
    }
    void SourceUnqueueBuffers(unsigned long source, long count, unsigned long* buffers)
    {
        if (!pfnSourceUnqueueBuffers) {
            void* proc = UseALGetProcAddress ? GetProcAddress("alSourceUnqueueBuffers") : ::GetProcAddress(Module, "alSourceUnqueueBuffers");
            pfnSourceUnqueueBuffers = (PFN_alSourceUnqueueBuffers)proc;
        }
        pfnSourceUnqueueBuffers(source, count, buffers);
    }
};
extern CAudioContext g_AudioContext;                     // 0x0143BDB0

class CSoundBuffer;
class CircularQueue {                                   // the sound's buffer queue (+0x54)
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
class CAudioObject {
public:
    unsigned char  _pad00[0x10];
    unsigned long  m_flags;                             // +0x10 (bits 0-6 type, bit 8 loop)
    unsigned char  _pad14[0x54 - 0x14];
    CircularQueue  m_queue;                             // +0x54
    bool IsLooping() const { return (m_flags >> 8) & 1; }
};

struct CAudioSource {                               // binder only: the landed stand-in spellings of two members of this voice class
    void ApplySound(CAudioObject* sound, __int64 now);                    // 0x00C72E00
    long QueueNextBuffer(CircularQueue* queue, __int64 now, bool force);  // 0x00C72C40
};

static inline bool IsPlaying(unsigned long source)
{
    long state;
    g_AudioContext.GetSourcei(source, 0x1010 /* AL_SOURCE_STATE */, &state);
    return state == 0x1012 /* AL_PLAYING */;
}

unsigned int CSalOpenALVoice::Update(CCodaSource* pSource, CREFTIME rtTime)
{
    CAudioObject* sound = reinterpret_cast<CAudioObject*>(pSource);
    reinterpret_cast<CAudioSource*>(this)->ApplySound(sound, rtTime);
    CircularQueue* queue = &sound->m_queue;
    unsigned long type = sound->m_flags & 0x7f;
    if (type == 1 || type == 0x10)
        g_AudioContext.SourcePlay(m_uiVoice);
    if ((unsigned char)(m_ffParams >> 7) & 1 && m_rtStop <= rtTime) {
        Stop(0);
        return 8;
    }
    if (queue->m_capacity) {
        long processed;
        g_AudioContext.GetSourcei(m_uiVoice, 0x1016 /* AL_BUFFERS_PROCESSED */, &processed);
        if (processed != 0) {
            for (; processed > 0; --processed) {
                --m_nQueued;
                unsigned long buffer;
                g_AudioContext.SourceUnqueueBuffers(m_uiVoice, 1, &buffer);
                reinterpret_cast<CCodaBufferQueue*>(queue)->Advance();
                pSource->QueueCallback();
            }
            if (queue->IsEmpty() || queue->m_items[queue->m_tail] == 0 || (queue->m_tail == 0 && !sound->IsLooping())) {
                m_pcBuffer = 0;
                return 0;
            }
            m_pcBuffer = queue->m_capacity ? reinterpret_cast<const CSalBuffer*>(queue->m_items[queue->m_tail]) : 0;
        }
        if (reinterpret_cast<CAudioSource*>(this)->QueueNextBuffer(queue, rtTime, sound->IsLooping()) != 0)
            return 0;
        if (!IsPlaying(m_uiVoice) && m_nQueued > 0)
            g_AudioContext.SourcePlay(m_uiVoice);
        return 2;
    } else {
        if (IsPlaying(m_uiVoice))
            return 2;
    }
    m_pcBuffer = 0;
    return 0;
}

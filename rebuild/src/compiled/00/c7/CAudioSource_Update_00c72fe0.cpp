// CSalOpenALVoice::PlayQueue(CCodaSource* pSource, CREFTIME rtTime) -- per-tick play of a queued (streaming) source on an OpenAL voice: on the first tick InitPlay and InitQueue (takes the first queued buffer's time); recalculate the parameters; until the buffer's play time comes return 1 (waiting), then force the next due buffer into the OpenAL queue: 0 when one was queued (or an error), 2 when nothing was ready
// Leaf: ?PlayQueue@CSalOpenALVoice@@UAEIPAVCCodaSource@@_J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C72FE0, 108 bytes, thiscall, ret 0Ch (the 64-bit time by value). Slot 8 of the OpenAL
//   voice vftables 0x012BEE40 (??_7CSalOpenALVoice), 0x012B8CC8 (??_7CSalOpenAL3DVoice) and 0x012B8D48 (??_7CSalOpenAL2DVoice).
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?PlayQueue@CSalOpenALVoice@@UAEIPAVCCodaSource@@_J@Z: the
//   same instruction sequence as retail (108 bytes both, 50 / 50 instructions, 0 structural differences, 1 layout-only difference;
//   R-NFB23-1), at the PlayQueue slot of the SDK's ??_7CSalOpenALVoice. No PDB set names it. Was the stand-in
//   ?Update@CAudioSource@@UAEJPAVCAudioObject@@_J@Z on a row-local voice model (NFB29 run pq).
// Callees: virtual InitPlay (slot 17); ?InitQueue@CSalBaseVoice@@IAEXPAVCCodaSource@@@Z 0x00C59BC0; and two non-virtual members of this
//   voice class that are still landed under stand-in spellings, bound here through the row-local binder CAudioSource so that their
//   spellings do not change in this run: ?ApplySound@CAudioSource@@QAEXPAVCAudioObject@@_J@Z 0x00C72E00 (the SDK body calls
//   CSalOpenALVoice::CalcParams at this point) and ?QueueNextBuffer@CAudioSource@@QAEJPAVCircularQueue@@_J_N@Z 0x00C72C40 (the SDK body
//   calls CSalOpenALVoice::UpdateQueue on the source's queue). Their respell is separate debt (D-NFB29-1).
// Shape: `r ? 0 : 2` on the queue result is neg / sbb / and -2 / add 2; `m_rtBufferPlay > rtTime` compares the high words signed and
//   the low words unsigned.
// Model: engine/CSalOpenALVoice.h (existing opt-in FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES declares the member), engine/CCodaSource.h
//   (Queue(), the CCodaBufferQueue at +0x54).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALBASEVOICE_QUEUE_PORT30
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_CTOR
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#include "engine/CSalOpenALVoice.h"
#include "engine/CCodaSource.h"

class CircularQueue;                                // stand-in spelling of the source's buffer queue in the landed callee 0x00C72C40
class CAudioObject;                                 // stand-in spelling of the source in the landed callee 0x00C72E00
struct CAudioSource {                               // binder only: the landed stand-in spellings of two members of this voice class
    void ApplySound(CAudioObject* sound, __int64 now);                    // 0x00C72E00
    long QueueNextBuffer(CircularQueue* queue, __int64 now, bool force); // 0x00C72C40
};

unsigned int CSalOpenALVoice::PlayQueue(CCodaSource* pSource, CREFTIME rtTime)
{
    CAudioSource* pThis = reinterpret_cast<CAudioSource*>(this);
    if (!m_pcBuffer) {
        InitPlay();
        InitQueue(pSource);
    }
    pThis->ApplySound(reinterpret_cast<CAudioObject*>(pSource), rtTime);
    if (m_rtBufferPlay > rtTime)
        return 1;
    return pThis->QueueNextBuffer(reinterpret_cast<CircularQueue*>(&pSource->Queue()), rtTime, true) ? 0 : 2;
}

// CSalOpenALVoice::UpdateQueue(const CCodaBufferQueue& rcQueue, CREFTIME rtTime, bool bForce) -- feed the next due queued buffer to the OpenAL source: when the source still has room and the queue slot is valid (slot 0 only when forced) and its time has come, get the buffer's OpenAL id, queue it with alSourceQueueBuffers and advance the add index
// Leaf: ?UpdateQueue@CSalOpenALVoice@@AAEHABVCCodaBufferQueue@@_J_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C72C40, 186 bytes, thiscall, ret 10h. Callers 0x00C73036 (PlayQueue 0x00C72FE0) and
//   0x00C73213 (Update 0x00C73050), its only retail references.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?UpdateQueue@CSalOpenALVoice@@AAEHABVCCodaBufferQueue@@_J_N@Z:
//   the same instruction sequence as retail (186 bytes both, 71 / 71 instructions, 0 structural differences, 10 layout-only differences;
//   compared over the catalog length), and the SDK bodies of PlayQueue and Update call it at the two retail call sites. No PDB set names
//   it. Was the stand-in ?QueueNextBuffer@CAudioSource@@QAEJPAVCircularQueue@@_J_N@Z on a row-local voice model (NFB30 run calc).
// Callees: the virtual GetBufferID (slot 19, +0x4C); three queue members and three platform members still landed under stand-in
//   spellings, bound through the row-local binders CircularQueue / CAudioContext so that their spellings do not change in this run (the
//   SDK relocations at the same sites name them, a one-source lead, F-NFB30-1): GetItemAtIndex 0x00C44430 (SDK
//   CCodaBufferQueue::IsBufferValid), GetItem 0x00C442C0 (GetBuffer), GetTime 0x00C442D0 (GetBufferTime); on the platform object
//   0x0143BDB0 GetError 0x00C4D960, SourceQueueBuffers 0x00C57690, CheckError 0x00C4DBE0 (the SDK's CSalOpenAL members of those names).
// Shape: one positive `&&` / `||` guard around a block that ends in its own `return 0`, and a positive `time <= rtTime` test inside (jg
//   first on the high word): both `return 0` epilogues sit at the end; the buffer id local lives in the dead bForce argument slot;
//   `m_nQueueAdd > 0` is the unsigned ja; the negative results of GetBufferID and CheckError are returned as they are.
// Model: engine/CSalOpenALVoice.h for the self (B's existing opt-ins FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31 / PLAYQUEUE_PASS31
//   declare the member; m_uiVoice +0x58, m_nQueueAdd +0x5C, m_nQueued +0x60), engine/CCodaBufferQueue.h (GetSize).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_CTOR
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#include "engine/CCodaSource.h"
#include "engine/CSalOpenALVoice.h"
struct CItem;
class CircularQueue {                                    // binder only: the landed stand-in spellings of three CCodaBufferQueue members
public:
    bool GetItemAtIndex(unsigned long index);            // 0x00C44430
    CItem* GetItem(unsigned long index);                 // 0x00C442C0
    __int64 GetTime(unsigned long index);                // 0x00C442D0
};
struct CAudioContext {                                   // stand-in model of the platform object (F-NFB28-1): out-of-line members only
    long GetError();                                                                // 0x00C4D960
    void SourceQueueBuffers(unsigned long source, long count, const unsigned long* buffers);   // 0x00C57690
    long CheckError();                                                              // 0x00C4DBE0
};
extern CAudioContext g_AudioContext;                     // 0x0143BDB0

int CSalOpenALVoice::UpdateQueue(const CCodaBufferQueue& rcQueue, CREFTIME rtTime, bool bForce)
{
    CircularQueue* queue = (CircularQueue*)&rcQueue;
    if (m_nQueued != rcQueue.GetSize() && queue->GetItemAtIndex(m_nQueueAdd) && (m_nQueueAdd > 0 || bForce)) {
        CItem* item = queue->GetItem(m_nQueueAdd);
        if (queue->GetTime(m_nQueueAdd) <= rtTime) {
            unsigned int bufferId;
            int result = GetBufferID(*reinterpret_cast<CSalBuffer*>(item), bufferId);
            if (result < 0)
                return result;
            g_AudioContext.GetError();
            g_AudioContext.SourceQueueBuffers(m_uiVoice, 1, (const unsigned long*)&bufferId);
            result = g_AudioContext.CheckError();
            if (result < 0)
                return result;
            ++m_nQueued;
            m_nQueueAdd = (m_nQueueAdd + 1) % rcQueue.GetSize();
        }
        return 0;
    }
    return 0;
}

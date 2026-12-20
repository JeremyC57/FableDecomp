// CSalOpenALVoice::UpdateQueue(const CCodaBufferQueue& rcQueue, CREFTIME rtTime, bool bForce) -- feed the next due queued buffer to the OpenAL source: when the source still has room and the queue slot is valid (slot 0 only when forced) and its time has come, get the buffer's OpenAL id, queue it with alSourceQueueBuffers and advance the add index
// Leaf: ?UpdateQueue@CSalOpenALVoice@@AAEHABVCCodaBufferQueue@@_J_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C72C40, 186 bytes, thiscall, ret 10h. Callers 0x00C73036 (PlayQueue 0x00C72FE0) and
//   0x00C73213 (Update 0x00C73050), its only retail references.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?UpdateQueue@CSalOpenALVoice@@AAEHABVCCodaBufferQueue@@_J_N@Z:
//   the same instruction sequence as retail (186 bytes both, 71 / 71 instructions, 0 structural differences, 10 layout-only differences;
//   compared over the catalog length), and the SDK bodies of PlayQueue and Update call it at the two retail call sites. No PDB set names
//   it. Was the stand-in ?QueueNextBuffer@CAudioSource@@QAEJPAVCircularQueue@@_J_N@Z on a row-local voice model (NFB30 run calc).
// Callees: the virtual GetBufferID (slot 19, +0x4C); the queue's CCodaBufferQueue::IsBufferValid 0x00C44430, GetBuffer 0x00C442C0 and
//   GetBufferTime 0x00C442D0 (GameCODA SDK names, out of line in retail and strong in the SDK's CodaBufferQueue.obj; declared by
//   FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31; CX1_CODAQ_1 retired the row-local binder CircularQueue and its stand-in spellings
//   GetItemAtIndex / GetItem / GetTime); on the platform object ?g_OpenAL@@3VCSalOpenAL@@A 0x0143BDB0 (engine/CSalOpenAL.h) the
//   out-of-line copies ?GetError@CSalOpenAL@@QAEHXZ 0x00C4D960, ?SourceQueueBuffers@CSalOpenAL@@QAEXIIPAI@Z 0x00C57690 and
//   ?CheckError@CSalOpenAL@@QAEHXZ 0x00C4DBE0 (header inlines this function does not expand).
// Shape: one positive `&&` / `||` guard around a block that ends in its own `return 0`, and a positive `time <= rtTime` test inside (jg
//   first on the high word): both `return 0` epilogues sit at the end; the buffer id local lives in the dead bForce argument slot;
//   `m_nQueueAdd > 0` is the unsigned ja; the negative results of GetBufferID and CheckError are returned as they are.
// Model: engine/CSalOpenALVoice.h for the self (B's existing opt-ins FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31 / PLAYQUEUE_PASS31
//   declare the member; m_uiVoice +0x58, m_nQueueAdd +0x5C, m_nQueued +0x60), engine/CCodaBufferQueue.h (GetSize and the three queue members).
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
int CSalOpenALVoice::UpdateQueue(const CCodaBufferQueue& rcQueue, CREFTIME rtTime, bool bForce)
{
    if (m_nQueued != rcQueue.GetSize() && rcQueue.IsBufferValid(m_nQueueAdd) && (m_nQueueAdd > 0 || bForce)) {
        CSalBuffer& buffer = rcQueue.GetBuffer(m_nQueueAdd);
        if (rcQueue.GetBufferTime(m_nQueueAdd) <= rtTime) {
            unsigned int bufferId;
            int result = GetBufferID(buffer, bufferId);
            if (result < 0)
                return result;
            g_OpenAL.GetError();
            g_OpenAL.SourceQueueBuffers(m_uiVoice, 1, &bufferId);
            result = g_OpenAL.CheckError();
            if (result < 0)
                return result;
            ++m_nQueued;
            m_nQueueAdd = (m_nQueueAdd + 1) % rcQueue.GetSize();
        }
        return 0;
    }
    return 0;
}

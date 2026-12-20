// CCodaSource::QueueBuffer(CSalBuffer* pBuffer, CREFTIME rtPlay) -- queue a buffer on the source: when the source can play it, take a use of the buffer (a failed result goes to the context's error latch) and add it with its play time to the +0x54 buffer queue
// Leaf: ?QueueBuffer@CCodaSource@@QAE_NPAVCSalBuffer@@_J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43F80, 71 bytes (+ int3 padding), __thiscall `ret 0Ch`, returns bool.
// Identity (CX1_CODASRCQ_1): GameCODA SDK 2.10 CODAApi.lib CodaSource.obj ?QueueBuffer@CCodaSource@@QAE_NPAVCSalBuffer@@_J@Z is
//   71 bytes and byte-identical to retail with its relocations masked (CanPlayBuffer, CSalBuffer::Use, CODA.SetError,
//   CCodaBufferQueue::AddBuffer at the same offsets). One source (the SDK; no PDB name set has GameCODA classes):
//   descriptive_names line. Was the libpk light name CAudioObject::PlaySource(CSoundBuffer*, unsigned __int64); its only caller
//   is the API forwarder _CODA_SourceQueueBuffer@16 0x00C35A10 (respelt in this kit).
// Callees: 0x00C43D30 (the SDK's private CCodaSource::CanPlayBuffer; landed ?CanUseBuffer@CAudioObject@@QAE_NPAUCSoundBuffer@@@Z),
//   0x00C3C750 (CSalBuffer::Use in the SDK; landed caller spelling ?CreateHardwareBuffer@CSoundBuffer@@QAEJXZ), CCodaContext::SetError
//   0x00C3D090 on the context 0x0143BB58, the +0x54 queue's AddBuffer 0x00C44460 (landed stand-in spelling CircularQueue::Enqueue,
//   respelt by CX1_CODAQ_1). Every callee keeps its landed spelling through stand-in casts until its own kit.
// Model: engine/CCodaSource.h with the add-only opt-in FABLE_RETAIL_CCODASOURCE_QUEUE_API.
#define FABLE_RETAIL_CCODASOURCE_QUEUE_API
#include "engine/CCodaSource.h"

struct CSoundBuffer {                           // landed stand-in spelling of the buffer (CSalBuffer)
    long CreateHardwareBuffer();                // 0x00C3C750
};

class CCodaContext { public:
    void SetError(int a0);   // 0x00C3D090 (Ego_r.pdb ?SetError@CCodaContext@@QAEXH@Z)
};
class CAudioSystem {
};
extern CAudioSystem g_audioSystem;              // 0x0143BB58

class CircularQueue {                           // landed stand-in of CCodaBufferQueue (CX1_CODAQ_1 respells it)
public:
    bool Enqueue(CSoundBuffer* buffer, unsigned __int64 startTime);   // 0x00C44460
};
class CAudioObject {                            // landed stand-in spelling of 0x00C43D30 (CCodaSource::CanPlayBuffer)
public:
    bool CanUseBuffer(CSoundBuffer* buffer);    // 0x00C43D30
};

bool CCodaSource::QueueBuffer(CSalBuffer* pBuffer, CREFTIME rtPlay)
{
    CSoundBuffer* buffer = reinterpret_cast<CSoundBuffer*>(pBuffer);
    if (reinterpret_cast<CAudioObject*>(this)->CanUseBuffer(buffer)) {
        long hr = buffer->CreateHardwareBuffer();
        if (hr < 0) {
            ((CCodaContext*)&g_audioSystem)->SetError(hr);
            return false;
        }
        return reinterpret_cast<CircularQueue&>(m_Queue).Enqueue(buffer, (unsigned __int64)rtPlay);
    }
    return false;
}

// CCodaBufferQueue::AddBuffer(CSalBuffer* pBuffer, CREFTIME rtPlay) -- add a buffer at the add slot: the first buffer fixes the queue's format, later ones must match it (else error -14); a full add slot is error -15; the buffer is add-ref'd, stored with its play time and the add index wraps at the buffer count
// Leaf: ?AddBuffer@CCodaBufferQueue@@AAE_NPAVCSalBuffer@@_J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C44460, 228 bytes, thiscall `ret 0Ch`, returns bool.
// Identity (CX1_CODAQ_1): GameCODA SDK 2.10 CODAApi.lib CodaBufferQueue.obj ?AddBuffer@CCodaBufferQueue@@AAE_NPAVCSalBuffer@@_J@Z
//   (strong, private, 229 bytes) has the same structure (CSalBufferBase::GetDesc, the format test with SetError -14, the slot test
//   with SetError -15, CCodaRefCounter::IncRefCount) but the bytes differ (69 positions): structure matches SDK, bytes differ
//   (native fork). SDK name, descriptive_names line. Its only caller is CCodaSource::QueueBuffer 0x00C43F80. Was the descriptive
//   stand-in CircularQueue::Enqueue (the catalog label "CCreatureAction_FireMissileWeapon::ProcessAnimFrame" is wrong).
// Callees: the buffer's descriptor 0x00C3C4A0 (this row's landed spelling CSoundBuffer::GetDesc kept; returns buffer + 0x10; the
//   28-byte block is copied whole), the buffer add-ref 0x00C3C5D0 (CCodaRefCounter::IncRefCount since CX1_CODAREF_1; was the stand-in CSoundBuffer::AddRef), CCodaContext::SetError
//   0x00C3D090 on the context 0x0143BB58 (landed g_audioSystem kept).
// Shape: the format test is an inline `matches` flag (retail's hoisted `mov al,1`, `xor al,al` on the first mismatch).
// Model: engine/CCodaBufferQueue.h with the add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_SDK (declares the member).
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#include "engine/CCodaBufferQueue.h"
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#include "engine/CSalBuffer.h"     // CCodaRefCounter::DecRefCount / IncRefCount (CX1_CODAREF_1)

struct SBufferDesc {                            // 28 bytes at the buffer + 0x10
    CQUEUEFORMAT  Format;                       // +0x00 (the queue format's three words)
    unsigned long Rest[4];                      // +0x0c
};
struct CSoundBuffer {                           // landed spelling of the buffer's descriptor callee
    const SBufferDesc* GetDesc() const;        // 0x00C3C4A0 (returns this + 0x10)
};
class CCodaContext { public:
    void SetError(int a0);   // 0x00C3D090 (Ego_r.pdb ?SetError@CCodaContext@@QAEXH@Z)
};
class CAudioSystem {
};
extern CAudioSystem g_audioSystem;              // 0x0143BB58

bool CCodaBufferQueue::AddBuffer(CSalBuffer* pBuffer, CREFTIME rtPlay)
{
    CSoundBuffer* buffer = reinterpret_cast<CSoundBuffer*>(pBuffer);
    SBufferDesc format = *buffer->GetDesc();
    bool matches = true;
    if (m_nBuffers != 0 && m_Format.ffFormat == 0)
        m_Format = format.Format;
    else {
        if (m_Format.ffFormat != format.Format.ffFormat)
            matches = false;
        if (m_Format.nChannels != format.Format.nChannels)
            matches = false;
        if (!matches) {
            ((CCodaContext*)&g_audioSystem)->SetError(-14);
            return false;
        }
    }
    if (m_ppBuffer[m_nAdd] != 0) {
        ((CCodaContext*)&g_audioSystem)->SetError(-15);
        return false;
    }
    if (!pBuffer->IncRefCount())
        return false;
    m_ppBuffer[m_nAdd] = pBuffer;
    m_pPlayTime[m_nAdd] = rtPlay;
    if (m_nBuffers == ++m_nAdd)
        m_nAdd = 0;
    return true;
}

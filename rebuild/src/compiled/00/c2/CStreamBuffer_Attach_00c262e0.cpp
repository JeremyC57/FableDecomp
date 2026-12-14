// CStreamBuffer::Attach(CPanel* panel, CSample* sample, long handle, long users) -- take a reference on the sample, copy its format (minus the header), record the pool handle and user count, queue the buffer as loading and lock its pool block
// Vendor naming wave V1 (one address, one name): 0x00C283C0 ?Lock@PKCHandleBasedMemoryPool@@QAEXJ@Z (was ?Lock@CHandleBasedMemoryPool@@QAEXJ@Z)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C262E0, 162 bytes (`ret 10h`). Descriptive names (no PDB covers the libpk
//   audio library): the manifest's "Thiscall_ParticleTrailSetup" is propagated. Callers: 0x00C218DB (right after
//   `operator new(0x2c)` + the buffer constructor 0x00C262A0) and 0x00C26940.
// Callees: CSample::AddRef @ 0x00C1EA30, CSample::GetStreamBlockPrefix @ 0x00C1E9C0, the sample's virtual slots 5
//   (header size, twice) and 4 (looping flag), the panel's loading queue (+0x314) Add (slot 9),
//   PKCHandleBasedMemoryPool::Lock @ 0x00C283C0 on the panel's pool (+0x360).
// Shape: the format is a POD struct assignment (five dword moves through ebx, the destination pointer kept in edi
//   for the later `m_format.m_dataSize -=`); the data size is assigned and then incremented in a second statement.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c262e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Attach@CStreamBuffer@@QAEXPAUCSoundEventManager@@PAUCSample@@JJ@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk stream buffer state. See PROOF.md.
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

void CStreamBuffer::Attach(CSoundEventManager* manager, CSample* sample, long handle, long users)
{
    m_state = 1;
    m_pSample = sample;
    reinterpret_cast<CSoundSample*>(sample)->AddRef();
    m_format = m_pSample->m_format;
    m_dataSize = m_pSample->GetStreamBlockPrefix();
    m_dataSize += m_pSample->GetHeaderSize();
    m_format.m_length -= m_pSample->GetHeaderSize();
    m_handle = handle;
    m_lastUse = 0;
    m_users = users;
    Compressed = static_cast<unsigned char>(m_pSample->IsCompressed());
    manager->m_events.LoadingBuffers.Add(this);
    manager->m_events.Pool.Lock(m_handle);
}

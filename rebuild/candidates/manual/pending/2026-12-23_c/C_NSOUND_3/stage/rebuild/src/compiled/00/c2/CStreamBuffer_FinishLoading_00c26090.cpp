// CStreamBuffer::FinishLoading(CSoundEventManager* manager, long success) -- end a buffer's load: unlock its pool block and drop its users; unwrap a compressed chunk in place; decode ADPCM data into a newly allocated PCM block that replaces the old one; then move the buffer from the loading queue to the idle and cached queues with a fresh LRU stamp (state 3); -1 on any failure, else 0
// Pool callees: the libpk/audio-library build of the pool is spelled PKCHandleBasedMemoryPool (its vtable; no RTTI, no PDB) so its Lock 0x00C283C0 / Unlock 0x00C283E0 / GetPointerFromHandle 0x00C28380 never share a symbol with the engine copy (0x00A026F0 / 0x00A02710 / 0x00A026B0, Ego_r names). Owner decision 2026-10-31.
// Naming (kit C_DRIVERTAB_1, 2026-12-26): 0x00C2D920 is ?GetPCMBufferSize@CAudioFormat@@QAEKXZ (was a member of CSoundFormat), 0x00C34630 ?DecodeAdpcmToPcm@@YIJPAUCAudioFormat@@PBXPAXK@Z (was DecodeSoundData_00c34630), as their rows have them.
// Leaf: ?FinishLoading@CStreamBuffer@@QAEJPAUCSoundEventManager@@J@Z

#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50
#define FABLE_RETAIL_LIBPK_STREAM_BUFFER_PASS22
#define FABLE_RETAIL_CAUDIOFORMAT_CHECKPLAYABLE_DECL
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#include "libpk/CAudioFormat.h"
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_STATE_OWNER_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RETRY_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CStreamBuffer.h"

long __fastcall ReadChunkExtent_00c347b0(void* first, void* second, long* outStart, long* outEnd);   // 0x00C347B0
long __fastcall DecodeAdpcmToPcm(CAudioFormat* format, const void* source, void* destination, unsigned long destinationSize);   // 0x00C34630

long CStreamBuffer::FinishLoading(CSoundEventManager* manager, long success)
{
    PKCHandleBasedMemoryPool* pool = &manager->m_events.Pool;
    pool->Unlock(m_handle);
    long users = m_users;
    m_users = 0;
    if (m_pSample == 0 || success == 0)
        return -1;
    if (Compressed) {
        pool->Lock(m_handle);
        void* src = (char*)pool->GetPointerFromHandle(m_handle) + m_dataSize;
        long start;
        long end;
        long result = ReadChunkExtent_00c347b0(src, (void*)m_format.m_length, &start, &end);
        pool->Unlock(m_handle);
        if (result < 0)
            return -1;
        m_dataSize += start;
        m_format.m_length = end;
        Compressed = false;
    }
    if (m_format.CheckPlayable() < 0) {
        unsigned long pcmSize = m_format.GetPCMBufferSize();
        long handle = manager->m_events.AllocateHandle(manager, pcmSize, users);
        if (handle < 0)
            return -1;
        pool->Lock(m_handle);
        pool->Lock(handle);
        char* src = (char*)pool->GetPointerFromHandle(m_handle) + m_dataSize;
        void* dst = pool->GetPointerFromHandle(handle);
        long result = DecodeAdpcmToPcm(&m_format, src, dst, pcmSize);
        pool->Unlock(handle);
        pool->Unlock(m_handle);
        pool->Free(m_handle);
        m_handle = handle;
        m_dataSize = 0;
        if (result < 0)
            return -1;
    }
    manager->m_events.LoadingBuffers.Remove(this);
    m_lastUse = manager->m_events.UseStamp;
    manager->m_events.UseStamp++;
    manager->m_events.IdleBuffers.Add(this);
    manager->m_events.CachedBuffers.Add(this);
    m_state = 3;
    return 0;
}

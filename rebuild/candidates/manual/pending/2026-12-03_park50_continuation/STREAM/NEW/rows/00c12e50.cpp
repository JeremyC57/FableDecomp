// CSoundEventManager::PlayEvent(LHA::CBank& bank, unsigned int key, unsigned int size, const LHA::CEventPlayOptions& options) -- EH-framed,
// under the library lock @ 0x0143BB14: a resident sample with a driver plays at once through StartEvent 0x00C12CD0; otherwise a
// block-aligned pooled request is allocated, filled, activated and handed to the bank's stream reader (slot 1), and is released and
// deleted again when the reader refuses it. Returns the event index, the request id, or -1.
// Leaf: ?PlayEvent@CSoundEventManager@@UAEHAAVCBank@LHA@@IIABVCEventPlayOptions@3@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C12E50, 741 bytes; table 0x012B2748 slot 14 (+0x38).
// Names: the method and its signature are the LHA::CEngine bank overload of PlayEvent at vftable +0x38 (Ego_r LF_CLASS 0x62CC0,
//   FableWin 0x70BEC; the receipt is Codex park50 LHA_ABI.tsv, a one-source lead on this lane: descriptive line). CSoundEventManager
//   is the libpk descriptive class (no PDB). Callees are their landed selfs; the lock is g_settingsLock (wfm4 AUDIO choice, debt).
// Source: Codex park50 streamed-event candidate, ported onto the HEAD libpk models (CStreamSoundBank, not CScriptHost) under the
//   add-only opt-in FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT (P50STREAM).
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_STREAMED_TYPED_MANAGER_PASS23
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_LIBPK_STREAM_BUFFER_PASS22
#include <new>
#include "libpk/CSoundEventManager.h"
#include "libpk/CPooledResource.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_settingsLock;        // 0x0143BB14

int CSoundEventManager::PlayEvent(LHA::CBank& source, unsigned int position, unsigned int size, const LHA::CEventPlayOptions& settings)
{
    PKCProtectionInstance lock(&g_settingsLock);
    CStreamSoundBank& bank = static_cast<CStreamSoundBank&>(source);
    if (bank.m_pStream == 0)
        return -1;
    void* sample = bank.m_samples.FindByKey(&position);
    if (sample) {
        CDriver* driver = static_cast<CDriver*>(bank.m_drivers.FindByKey(&sample));
        if (driver) {
            CPKVoiceParams params;
            params.Load(settings);
            CSoundEvent* entry = StartEvent(driver, 0, &params, 0);
            if (entry)
                return entry->Index;
            return -1;
        }
    }
    long padding = bank.m_padding;
    unsigned long offset = GetStreamBlockOffset(bank.m_pStream, position);
    long tail = GetStreamBlockTail(bank.m_pStream, position, size);
    long handle = m_events.AllocateHandle(this, tail + offset + size, padding);
    if (handle < 0)
        return -1;
    m_events.Pool.Lock(handle);
    CPooledResource* request = new CPooledResource;
    long id = m_nextId++;
    request->m_id = id;
    request->m_handle = handle;
    request->m_flag = 0;
    request->m_pBank = &bank;
    request->m_offset = offset;
    request->m_tail = tail;
    request->m_size = size;
    request->m_key = position;
    request->m_padding = padding;
    request->m_params.Load(settings);
    request->Activate(this);
    if (!bank.m_pStream->Read(request->GetFirstBlock(), request->GetBlockCount(), offset + size,
                               m_events.Pool.GetPointerFromHandle(handle), request, StreamOwner)) {
        m_events.Pool.Unlock(handle);
        request->Release(this);
        delete request;
        return -1;
    }
    return id;
}

// CStreamLoadHandler::Process(CPooledResource* request) -- the libpk stream worker's request handler (slot 0 of vtable 0x012B4018):
// under the audio lock, release the request's pool block; for a live, non-empty request copy its 0x24-byte sample header out of
// the pool, find (or create from the header's format, attaching a new stream buffer that finishes loading) the bank sample, then
// find (or create from the header's play parameters) its driver and start it on the owner; finally release and delete the request
// Flags: /EHsc
// Leaf: ?Process@CStreamLoadHandler@@UAEXPAVCPooledResource@@@Z
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C267E0, 577 bytes, `ret 4`, EH-framed (the scoped lock; state 1 around `new CStreamBuffer`).
// Identity (descriptive: libpk / GameCODA has no PDB or RTTI): vtable 0x012B4018 has this one slot; the landed constructor
//   0x00C26A30 builds the handler at +4 of its owner (vtable 0x012B4018, owner pointer +4) and the worker over it at +0xC; the landed
//   PKCWorkerThread::ProcessNextRequest 0x00C26B20 calls the handler's slot 0 with each popped request. The catalog's
//   "UIManager_UpdateHeroEquipment" is a propagated label; the row was grouped with CHandleBasedMemoryPool only because it calls the
//   pool's Lock / Unlock / GetPointerFromHandle. Twin: 0x00C26DE0 (slot 0 of vtable 0x012B402C, the stream worker's handler).
// Callees: PKCProtectionInstance 0x00C0FFC0 / ~PKCProtectionInstance 0x00C0FFE0 over the lock 0x0143BB14;
//   PKCHandleBasedMemoryPool::Unlock 0x00C283E0 / Lock 0x00C283C0 / GetPointerFromHandle 0x00C28380 (owner +0x360);
//   CPooledResource::IsActive 0x00C265A0 / Release 0x00C265B0 / ~CPooledResource 0x00C26550; CSampleHeader::GetFormat 0x00C356F0 /
//   FillPlayParameters 0x00C35770; the bank's sample and driver caches (virtual slot 17 at +0x38 / +0x50), CreateBufferedSample 0x00C0E7E0,
//   CreateDriver 0x00C0E870; operator new 0x00BFEA1A, CStreamBuffer() 0x00C262A0, Attach 0x00C262E0, FinishLoading 0x00C26090,
//   Release 0x00C26390, ~CStreamBuffer 0x00C26400, operator delete 0x00BFE9BC; CSoundPlayParameters() 0x00C1BD10; the owner's
//   StartEvent 0x00C12CD0.
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_CAUDIOFORMAT_DEFAULT_CTOR
#define FABLE_RETAIL_CPOOLEDRESOURCE_ISACTIVE_P50
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_LIBPK_REQUEST_HANDLERS
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50
#define FABLE_RETAIL_LIBPK_STREAM_BUFFER_PASS22
struct CPhysicalPlayer;
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CStreamSoundBank.h"
#include "libpk/CCustomDriver.h"
#include "libpk/CStreamBuffer.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CPooledResource.h"
#include "libpk/PKCRequestHandlers.h"
extern PKCCriticalSection g_soundSystemLock;                  // 0x0143BB14

class CSampleHeader { public:                               // the 0x24-byte header at the front of a pooled sample block
    unsigned char _body[0x24];
    long GetFormat(CAudioFormat* format, unsigned long length) const;  // 0x00C356F0
    long FillPlayParameters(CSoundPlayParameters& params) const; // 0x00C35770
};

void CStreamLoadHandler::Process(CPooledResource* request)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    Owner->m_events.Pool.Unlock(request->m_handle);
    if (request->m_flag != 0 && request->IsActive() && request->m_size > 0x24) {
        Owner->m_events.Pool.Lock(request->m_handle);
        char* block = (char*)Owner->m_events.Pool.GetPointerFromHandle(request->m_handle);
        CSampleHeader header = *(const CSampleHeader*)(block + request->m_offset);
        Owner->m_events.Pool.Unlock(request->m_handle);
        CSample* sample = request->m_pBank->m_bufferedSamples.FindByKey(request->m_key);
        if (sample == 0) {
            CAudioFormat format;
            if (header.GetFormat(&format, request->m_size) >= 0) {
                sample = request->m_pBank->CreateBufferedSample(&format, request->m_key, 0x24, 1);
                CStreamBuffer* buffer = new CStreamBuffer;
                buffer->Attach(Owner, sample, request->m_handle, request->m_padding);
                request->m_handle = -1;
                if (buffer->FinishLoading(Owner, 1) < 0) {
                    buffer->Release(Owner);
                    delete buffer;
                    sample = 0;
                }
            }
        }
        if (sample) {
            CDriver* driver = request->m_pBank->m_drivers.FindByKey(sample);
            if (driver == 0) {
                CSoundPlayParameters params;
                if (header.FillPlayParameters(params) >= 0)
                    driver = request->m_pBank->CreateDriver(sample, params);
            }
            if (driver)
                Owner->StartEvent(driver, 0, &request->m_params, &request->m_id);
        }
    }
    request->Release(Owner);
    delete request;
}

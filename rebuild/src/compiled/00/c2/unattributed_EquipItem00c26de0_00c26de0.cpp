// CStreamCompletionHandler::Process(CStreamBuffer* buffer) -- a streamed read has ended: under the module lock (0x0143BB14) the buffer finishes loading; its sample takes the result as state and the events that wait for it resume; after a failure the buffer is released and deleted
// Leaf: ?Process@CStreamCompletionHandler@@UAEXPAUCStreamBuffer@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C26DE0, oracle length 169 bytes, thiscall `ret 4`, EH-framed.
// Retail bytes:  ... mov esi,[item] ; movsx eax,byte ptr [esi+16h] ; mov ecx,[edi+4] ; push eax ; push ecx ; mov ecx,esi ; mov dword ptr [esp+24h],0 ; call FinishLoading ; mov ebx,eax ; mov eax,[esi] ; ...
// Identity: slot 0 of the class table 0x012B402C, which the owner of the stream worker (0x00C26E90) stores; the class comes from libpk/PKCRequestHandlers.h (kit C_EVENT_LISTS_1; libpk/CStreamBuffer.h had one without the interface).
//   Callees: CStreamBuffer::FinishLoading 0x00C26090, CStreamBuffer::Release 0x00C26390, ~CStreamBuffer 0x00C26400, CSoundEventManager::ResumeWaitingEvents 0x00C11950.
//   libpk has no PDB or RTTI; the names are descriptive (was the stand-in CItemManager_00c26de0::EquipItem).
// Shape: the signed byte (+0x16, LoadSuccess) is sign-extended for the long parameter; `result >= 0` is widened to the 16-bit state word of the sample (+0x1C).
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#define FABLE_RETAIL_LIBPK_REQUEST_HANDLERS
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CCustomDriver.h"
#include "libpk/CStreamBuffer.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CStreamCompletionHandler::Process(CStreamBuffer* buffer)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    long result = buffer->FinishLoading(Owner, buffer->LoadSuccess);
    CSample* sample = buffer->m_pSample;
    if (sample) {
        sample->m_state = result >= 0;
        Owner->ResumeWaitingEvents(sample);
    }
    if (result < 0) {
        buffer->Release(Owner);
        delete buffer;
    }
}

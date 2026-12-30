// CSample::LoadData(CSoundEventManager* manager, CStreamBuffer* buffer) -- copies the sample's data into the pool memory of the stream buffer and answers the result
// Leaf: ?LoadData@CSample@@QAEJPAUCSoundEventManager@@PAUCStreamBuffer@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1EA60, 31 bytes, thiscall, `ret 8`.
// Identity: the only caller is CSoundEvent::Play 0x00C21780, on the sample of the event. The names are descriptive (libpk is in no PDB name set and has no RTTI);
//   the class is that of libpk/CCustomDriver.h.
// Callees: CStreamBuffer::GetPoolData 0x00C26260, the virtual slot 2 of the sample, CopyData.
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
struct CStreamBuffer;
struct CSoundEventManager;
#include "libpk/CCustomDriver.h"
#include "libpk/CStreamBuffer.h"

long CSample::LoadData(CSoundEventManager* manager, CStreamBuffer* buffer)
{
    return CopyData(buffer->GetPoolData(manager));
}

// CReleaseBankBuffersVisitor::Visit(CStreamBuffer* buffer) -- a buffer that holds a sample of the visitor's bank lets the sample go
// Leaf: ?Visit@CReleaseBankBuffersVisitor@@UAEXPAUCStreamBuffer@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C21F00, 28 bytes, thiscall, `ret 4`.
// Identity: slot 0 of the two-slot vtable 0x012B3858 (slot 1 its scalar deleting destructor 0x00C242F0), sent over the loading buffers by
//   CSoundEventSet::ReleaseBankBuffers 0x00C22260. libpk has no PDB or RTTI; the class name is descriptive.
// Shape: a null test of the buffer's sample (+0), the compare of the sample's bank (+4), then the call with ecx = the buffer (`mov ecx,edx`).
//   CStreamSoundBank (the sample's +4) and CStreamSoundBank (the pooled resource's +0x20) are two landed descriptive models of the same bank object.
#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#define FABLE_RETAIL_LIBPK_STREAM_BUFFER_RELEASE_SAMPLE
#include "libpk/CCustomDriver.h"
#include "libpk/CStreamBuffer.h"
#include "libpk/CSoundEventSetVisitors.h"

void CReleaseBankBuffersVisitor::Visit(CStreamBuffer* buffer)
{
    if (buffer->m_pSample && buffer->m_pSample->m_pHost == (CStreamSoundBank*)m_pBank)
        buffer->ReleaseSample();
}

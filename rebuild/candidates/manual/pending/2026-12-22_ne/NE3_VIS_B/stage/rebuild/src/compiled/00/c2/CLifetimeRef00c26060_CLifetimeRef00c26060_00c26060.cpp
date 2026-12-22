// CStreamBuffer::ReleaseSample() -- drop the use count of the attached sample (@ 0x00C1EA40) and forget the sample
// Leaf: ?ReleaseSample@CStreamBuffer@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C26060, length 18 bytes.
// Identity: the only caller is slot 0 of the visitor 0x012B3858 (0x00C21F00), sent over the loading buffers of the event set; the sample is the word at +0 of the
//   buffer, which CStreamBuffer::Attach 0x00C262E0 stores and CStreamBuffer::Release 0x00C26390 releases the same way. It is a plain call there, not a destructor.
//   libpk has no PDB or RTTI; the member name is descriptive (was the stand-in CLifetimeRef_00c26060).
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#define FABLE_RETAIL_LIBPK_STREAM_BUFFER_RELEASE_SAMPLE
#include "libpk/CCustomDriver.h"
#include "libpk/CStreamBuffer.h"

void CStreamBuffer::ReleaseSample()
{
    m_pSample->Release();
    m_pSample = 0;
}

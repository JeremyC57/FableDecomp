// CStreamBuffer::~CStreamBuffer() -- empty destructor, out of line
// Leaf: ??1CStreamBuffer@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C26400, 1 byte: `ret`.
// Identity: called before operator delete on stream buffers that CStreamBuffer::Release 0x00C26390 has let go: 0x00C12140, 0x00C21780, 0x00C22080, 0x00C267E0 and
//   0x00C26DE0; libpk/CStreamBuffer.h declares it. libpk has no PDB or RTTI; the class name is descriptive (was the stand-in C00c26400::M).
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CCustomDriver.h"
#include "libpk/CStreamBuffer.h"

CStreamBuffer::~CStreamBuffer()
{
}

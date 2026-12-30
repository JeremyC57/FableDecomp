// Leaf: ?Covers@CStreamBuffer@@QAE_NJ@Z
// CStreamBuffer::Covers(long users) -- true when the buffer has at least that many users
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C26280.
// Name: descriptive (libpk has no PDB), the one that the caller 0x00C22080 binds.
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_LIBPK_STREAM_BUFFER_COVERS
#include "libpk/CAudioFormat.h"
#include "libpk/CStreamBuffer.h"

bool CStreamBuffer::Covers(long users)
{
    return (unsigned long)m_users >= (unsigned long)users;
}

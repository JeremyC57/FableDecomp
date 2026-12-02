// CPooledResource::GetFirstBlock
// Leaf: ?GetFirstBlock@CPooledResource@@QAEKXZ
// The stream request snapshots the aligned byte offset before consulting the bank reader for its block size.
#include "libpk/CStreamSoundBank.h"
#include "libpk/CPooledResource.h"

unsigned long CPooledResource::GetFirstBlock()
{
    const unsigned long aligned = m_key - m_offset;
    const unsigned long block = m_pBank->m_pStream->GetBlockSize();
    return aligned / block;
}

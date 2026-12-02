// CPooledResource::GetBlockCount
// Leaf: ?GetBlockCount@CPooledResource@@QAEKXZ
// The stream request snapshots the padded byte length before consulting the bank reader for its block size.
#include "libpk/CStreamSoundBank.h"
#include "libpk/CPooledResource.h"

unsigned long CPooledResource::GetBlockCount()
{
    const unsigned long paddedSize = m_tail + m_offset + m_size;
    const unsigned long block = m_pBank->m_pStream->GetBlockSize();
    return paddedSize / block;
}

// CRACBuffer::GetBlockCount() -- the number of blocks that the padded range covers
// Leaf: ?GetBlockCount@CRACBuffer@@QAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C4C2D0.
// Descriptive name: libpk is in no PDB, RTTI or string by this name; 0x00C3BF30 (CAudioFile::ReadRemote) calls it so.
#define FABLE_RETAIL_CRACBUFFER_BLOCKS
#include "libpk/CRACBuffer.h"

unsigned long CRACBuffer::GetBlockCount()
{
    return CheckAlignmentOffset(m_headPadding + m_tailPadding + m_size);
}

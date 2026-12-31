// CRACBuffer::GetFirstBlock() -- the number of the first block that the range touches
// Leaf: ?GetFirstBlock@CRACBuffer@@QAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C4C2C0.
// Descriptive name: libpk is in no PDB, RTTI or string by this name; 0x00C3BF30 (CAudioFile::ReadRemote) calls it so.
#define FABLE_RETAIL_CRACBUFFER_BLOCKS
#include "libpk/CRACBuffer.h"

unsigned long CRACBuffer::GetFirstBlock()
{
    return CheckAlignmentOffset(m_offset - m_headPadding);
}

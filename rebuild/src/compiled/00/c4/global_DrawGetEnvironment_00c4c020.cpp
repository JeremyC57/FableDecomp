// CRACBuffer::GetSize() -- the size of the range in bytes
// Leaf: ?GetSize@CRACBuffer@@QAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C4C020.
// Descriptive name: libpk is in no PDB, RTTI or string by this name; 0x00C3BF30 (CAudioFile::ReadRemote) calls it so.
#define FABLE_RETAIL_CRACBUFFER_BLOCKS
#include "libpk/CRACBuffer.h"

unsigned long CRACBuffer::GetSize()
{
    return m_size;
}

// CRACBuffer::GetHeadPadding() -- the bytes between the last alignment boundary and the start of the range
// Leaf: ?GetHeadPadding@CRACBuffer@@QAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C4C010.
// Descriptive name: libpk is in no PDB, RTTI or string by this name; 0x00C3BF30 (CAudioFile::ReadRemote) calls it so.
#define FABLE_RETAIL_CRACBUFFER_BLOCKS
#include "libpk/CRACBuffer.h"

unsigned long CRACBuffer::GetHeadPadding()
{
    return m_headPadding;
}

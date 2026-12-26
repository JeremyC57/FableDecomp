// StreamReader::Open(data, size) -- slot 1 of 0x012B4F9C: reads from the caller's memory, position at its start. CPKRiffReader::Open 0x00C42850 runs it first.
// Leaf: ?Open@StreamReader@@UAE_NPBXK@Z
// Name: descriptive; the class is that of libpk/CPKRiffReader.h. The landed name was that of a zlib class with the same three members.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C426C0.
// Naming (kit C_PKTABLES_2): the self was ?SetStreamInput@CCompressorZlib@@QAE_NPAXK@Z.
#include "libpk/CPKRiffReader.h"
bool StreamReader::Open(const void* data, unsigned long size)
{
    m_pBuffer = static_cast<const unsigned char*>(data);
    m_position = 0;
    m_size = size;
    return true;
}

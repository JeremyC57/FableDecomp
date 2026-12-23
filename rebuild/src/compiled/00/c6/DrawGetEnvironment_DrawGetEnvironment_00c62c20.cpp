// PKRASlaveObject_Local::GetBuffer() -- the buffer the reader fills (+0x14)
// Leaf: ?GetBuffer@PKRASlaveObject_Local@@QAEPAXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62C20, 4 bytes. Its caller 0x00C4C8B0 hands the result to the reader's Load.
// Name: libpk has no PDB; class and members are descriptive (libpk/PKRASlaveObject.h, after the file string ".\PKRASlaveObject_Local.cpp").
#include "libpk/PKRASlaveObject.h"

void* PKRASlaveObject_Local::GetBuffer()
{
    return m_pBuffer;
}

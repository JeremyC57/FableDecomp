// public: virtual unsigned long __thiscall CMemoryDataOutputStream::GetPosition(void) const
// Leaf: ?GetPosition@CMemoryDataOutputStream@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009945B0.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM
#include "engine/CMemoryDataOutputStream.h"

unsigned long CMemoryDataOutputStream::GetPosition() const
{
    return CurrentPosition;
}

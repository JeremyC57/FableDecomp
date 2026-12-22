// CBufferedRangeReader::GetCount() const -- size of the underlying buffered file
// Leaf: ?GetCount@CBufferedRangeReader@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3AA30, 5 bytes (`jmp PKCBufferedReader::GetSize`, 0x00C4AA30). Descriptive (libpk, no PDB): the shared header's name.
// The landed GetSize is not a const member (its landed callers bind that spelling), hence the cast.
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#define FABLE_RETAIL_PKCBUFFEREDREADER_GETSIZE_SEEK
#include "libpk/CSegmentFile.h"

unsigned long CBufferedRangeReader::GetCount() const
{
    return const_cast<PKCBufferedReader&>(Reader).GetSize();
}

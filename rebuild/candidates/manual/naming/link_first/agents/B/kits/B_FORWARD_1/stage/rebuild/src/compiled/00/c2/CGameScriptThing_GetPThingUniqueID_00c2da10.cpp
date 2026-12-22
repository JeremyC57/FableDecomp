// CSegmentFile::GetPosition() -- absolute file offset of the open segment's cursor
// Leaf: ?GetPosition@CSegmentFile@@QAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2DA10, 5 bytes (`jmp CBufferedRangeReader::GetPosition`, 0x00C3AA40). Descriptive (libpk, no PDB): the landed callers' name.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#define FABLE_RETAIL_CBUFFEREDRANGEREADER_GETPOSITION
#include "libpk/CSegmentFile.h"

unsigned long CSegmentFile::GetPosition()
{
    return Reader.GetPosition();
}

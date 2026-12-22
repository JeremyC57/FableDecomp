// CBufferedRangeReader::GetPosition() const -- absolute file offset of the range cursor: the cursor (+0x78) plus the range start (+0x70)
// Leaf: ?GetPosition@CBufferedRangeReader@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3AA40, 7 bytes, thiscall, plain `ret`.
// Identity: the members are CBufferedRangeReader's (libpk/CSegmentFile.h; landed SetRange 0x00C3AA50). CSegmentFile::GetPosition 0x00C2DA10 forwards here:
//   the reader is its first member. Was ?GetPosition@CSegmentFile@@QBEKXZ over a local model. Descriptive (libpk, no PDB).
// Shape: the cursor is loaded first.
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#define FABLE_RETAIL_CBUFFEREDRANGEREADER_GETPOSITION
#include "libpk/CSegmentFile.h"

unsigned long CBufferedRangeReader::GetPosition() const
{
    return ReadOffset + RangeStart;
}

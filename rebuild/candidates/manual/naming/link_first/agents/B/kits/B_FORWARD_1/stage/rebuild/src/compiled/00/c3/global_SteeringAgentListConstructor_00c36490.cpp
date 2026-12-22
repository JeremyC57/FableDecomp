// CSequenceTrack::Finish(unsigned long index) -- post the finish message for the track entry
// Leaf: ?Finish@CSequenceTrack@@QAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36490, 5 bytes (`jmp CSequenceTrack::PostFinish`, 0x00C363E0). Descriptive (libpk, no PDB): the landed caller's name.
#define FABLE_RETAIL_CSEQUENCETRACK_POSTFINISH
#include "libpk/CGridCursorOwners.h"

void CSequenceTrack::Finish(unsigned long index)
{
    PostFinish((void*)index);
}

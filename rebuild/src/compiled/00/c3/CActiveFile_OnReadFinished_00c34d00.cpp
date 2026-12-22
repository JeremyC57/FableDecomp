// CPtrArray<CPlaybackEntry*>::~CPtrArray() -- free the pointer block
// Leaf: ??1?$CPtrArray@PAVCPlaybackEntry@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34D00.
// Name: descriptive (the sound library has no PDB): destructor of the row pointer array at +0x04 of CRowTable; its growth function 0x00C34D40 is the one the landed CPtrArray<CPlaybackEntry*>::Add 0x00C35050 calls.
#define FABLE_RETAIL_CPTRARRAY_DTOR
#include "libpk/CPtrArray.h"

class CPlaybackEntry;
template CPtrArray<CPlaybackEntry*>::~CPtrArray();

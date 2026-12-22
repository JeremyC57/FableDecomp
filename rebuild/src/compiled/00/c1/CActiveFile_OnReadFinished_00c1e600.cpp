// CPtrArray<CBlendEntry*>::~CPtrArray() -- free the pointer block
// Leaf: ??1?$CPtrArray@PAUCBlendEntry@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1E600.
// Name: descriptive (the sound library has no PDB): destructor of the two pointer arrays (+0x08, +0x14) of the driver group 0x00C1E6D0 / 0x00C1E850; the landed CPtrArray<CBlendEntry*>::Add 0x00C1E8D0 works on them.
#define FABLE_RETAIL_CPTRARRAY_DTOR
#include "libpk/CPtrArray.h"

struct CBlendEntry;
template CPtrArray<CBlendEntry*>::~CPtrArray();

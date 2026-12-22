// CPtrArray<CSample*>::~CPtrArray() -- free the pointer block
// Leaf: ??1?$CPtrArray@PAUCSample@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0EF40.
// Name: descriptive (the sound library has no PDB): destructor of the member at +0x2C of the bank objects 0x00C0ECE0 / 0x00C0EDF0; its elements are CSample (0x00C0ECB1 calls CSample::IsUnreferenced on them), as in
//   the landed CPtrArray<CSample*>::Remove 0x00C1EBF0 and Grow 0x00C1EB30.
#define FABLE_RETAIL_CPTRARRAY_DTOR
#include "libpk/CPtrArray.h"

struct CSample;
template CPtrArray<CSample*>::~CPtrArray();

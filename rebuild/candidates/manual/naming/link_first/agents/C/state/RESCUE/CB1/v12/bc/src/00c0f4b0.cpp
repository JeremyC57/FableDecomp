// CFindDriverByIndex::`scalar deleting destructor'(unsigned int flags).
// Leaf: ??_GCFindDriverByIndex@@UAEPAXI@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F4B0, 30 bytes.
// Identity: slot 1 of table 0x012B2240. Descriptive.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
#define FABLE_RETAIL_CDRIVERVISITOR_CLASSES
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"
#include "libpk/CSoundSystemVisitors.h"

namespace {   // Fidelity: scaffolding, not retail
void* MakeOne()                                                         // makes the compiler write the table and its functions
{
    return new CFindDriverByIndex(0);
}
}

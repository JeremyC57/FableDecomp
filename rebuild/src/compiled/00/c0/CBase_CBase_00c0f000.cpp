// CFindDriverByIndex::~CFindDriverByIndex().
// Leaf: ??1CFindDriverByIndex@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F000, 7 bytes.
// Identity: destructor of the class of table 0x012B2240, which leaves that of CDriverVisitor (0x012B2238); 0x00C0F4B0 calls it. Descriptive.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ??1T@@QAE@XZ.
#define FABLE_RETAIL_CDRIVERVISITOR_CLASSES
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"
#include "libpk/CSoundSystemVisitors.h"

void DestroyVisitor(CFindDriverByIndex* visitor)                        // Fidelity: scaffolding, not retail; makes the compiler write the pick-any copy
{
    visitor->CFindDriverByIndex::~CFindDriverByIndex();
}

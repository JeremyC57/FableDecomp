// CDriverVisitor::`scalar deleting destructor'(unsigned int flags).
// Leaf: ??_GCDriverVisitor@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F010, 31 bytes.
// Identity: slot 1 of table 0x012B2238, the abstract visitor of a list of drivers. Descriptive.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ??_GCVtable_012b2238@@UAEPAXI@Z.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"
#include "libpk/CSoundSystemVisitors.h"

namespace {   // Fidelity: scaffolding, not retail
struct CAnyDriverVisitor : CDriverVisitor { CAnyDriverVisitor() { } virtual void Visit(CDriver*); };
void* MakeOne()                                                         // makes the compiler write the table and its functions
{
    return new CAnyDriverVisitor;
}
}

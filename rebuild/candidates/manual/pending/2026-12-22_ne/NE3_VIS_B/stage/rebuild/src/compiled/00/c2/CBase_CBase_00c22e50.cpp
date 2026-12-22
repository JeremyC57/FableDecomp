// CReleaseBankBuffersVisitor::~CReleaseBankBuffersVisitor() -- implicit destructor: only the base vtable store is left
// Leaf: ??1CReleaseBankBuffersVisitor@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C22E50, 7 bytes, thiscall.
// Identity: called by the deleting destructor 0x00C242F0, slot 1 of the vtable 0x012B3858, whose slot 0 0x00C21F00 is CReleaseBankBuffersVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B380C is left.
#include "libpk/CSoundEventSetVisitors.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the class's vtable and this row's leaf. File-local; never called.
void* MakeOne(const CReleaseBankBuffersVisitor& other)
{
    return new CReleaseBankBuffersVisitor(other);
}
}

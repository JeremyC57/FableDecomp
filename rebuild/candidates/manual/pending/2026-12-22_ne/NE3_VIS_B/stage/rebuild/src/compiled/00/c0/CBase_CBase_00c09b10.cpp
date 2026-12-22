// CPurgeOwnersVisitor::~CPurgeOwnersVisitor() -- implicit destructor: only the base vtable store is left
// Leaf: ??1CPurgeOwnersVisitor@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09B10, 7 bytes, thiscall.
// Identity: called by the deleting destructor 0x00C09B20, slot 1 of the vtable 0x012B1B70, whose slot 0 0x00C088C0 is CPurgeOwnersVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B1AA8 is left.
#include "libpk/CSoundSystemVisitors.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the class's vtable and this row's leaf. File-local; never called.
void* MakeOne(const CPurgeOwnersVisitor& other)
{
    return new CPurgeOwnersVisitor(other);
}
}

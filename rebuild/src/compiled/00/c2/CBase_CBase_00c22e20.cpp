// CFindResourceByEmitterVisitor::~CFindResourceByEmitterVisitor() -- implicit destructor: only the base vtable store is left
// Leaf: ??1CFindResourceByEmitterVisitor@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C22E20, 7 bytes, thiscall.
// Identity: called by the deleting destructor 0x00C242D0, slot 1 of the vtable 0x012B3848, whose slot 0 0x00C22DD0 is CFindResourceByEmitterVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B3804 is left.
#include "libpk/CSoundEventSetVisitors.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the class's vtable and this row's leaf. File-local; never called.
void* MakeOne(const CFindResourceByEmitterVisitor& other)
{
    return new CFindResourceByEmitterVisitor(other);
}
}

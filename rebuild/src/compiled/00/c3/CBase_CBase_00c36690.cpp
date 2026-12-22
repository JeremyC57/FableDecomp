// CAllocateVisitor::~CAllocateVisitor() -- implicit destructor: only the base vtable store is left
// Leaf: ??1CAllocateVisitor@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36690, 7 bytes, thiscall.
// Identity: called by the deleting destructor 0x00C366A0, slot 1 of the vtable 0x012B50CC, whose slot 0 0x00C36260 is CAllocateVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B465C is left.
#include "libpk/CAllocateVisitor.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the class's vtable and this row's leaf. File-local; never called.
void* MakeOne(const CAllocateVisitor& other)
{
    return new CAllocateVisitor(other);
}
}

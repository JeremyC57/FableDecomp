// CLoadMessageVisitor::~CLoadMessageVisitor() -- implicit destructor: only the base vtable store is left
// Leaf: ??1CLoadMessageVisitor@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30A40, 7 bytes, thiscall.
// Identity: called by the deleting destructor 0x00C30A50, slot 1 of the vtable 0x012B4C28, whose slot 0 0x00C307D0 is CLoadMessageVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B4C20 is left.
#include "libpk/CLoadLogVisitor.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the class's vtable and this row's leaf. File-local; never called.
void* MakeOne(const CLoadMessageVisitor& other)
{
    return new CLoadMessageVisitor(other);
}
}

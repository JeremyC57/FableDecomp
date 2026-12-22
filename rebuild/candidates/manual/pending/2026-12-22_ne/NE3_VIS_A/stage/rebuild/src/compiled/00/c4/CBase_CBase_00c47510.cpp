// CAmbientChannelUpdateVisitor::~CAmbientChannelUpdateVisitor() -- implicit destructor: only the base vtable store is left
// Leaf: ??1CAmbientChannelUpdateVisitor@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47510, 7 bytes, thiscall.
// Identity: called by the deleting destructor 0x00C47520, slot 1 of the vtable 0x012B7E50, whose slot 0 0x00C46F60 is CAmbientChannelUpdateVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B7E40 is left.
#include "libpk/CAmbientVisitors.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the class's vtable and this row's leaf. File-local; never called.
void* MakeOne(const CAmbientChannelUpdateVisitor& other)
{
    return new CAmbientChannelUpdateVisitor(other);
}
}

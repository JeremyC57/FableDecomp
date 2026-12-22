// CFindResourceByEmitterVisitor::`scalar deleting destructor'(unsigned int) -- calls the implicit destructor 0x00C22E20, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCFindResourceByEmitterVisitor@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C242D0, 30 bytes, thiscall `ret 4`.
// Identity: slot 1 of the vtable 0x012B3848, whose slot 0 0x00C22DD0 is CFindResourceByEmitterVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive.
// Shape: /EHsc -- without it VC7.1 expands the destructor here (31 bytes).
#include "libpk/CSoundEventSetVisitors.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the class's vtable and this row's leaf. File-local; never called.
void* MakeOne(const CFindResourceByEmitterVisitor& other)
{
    return new CFindResourceByEmitterVisitor(other);
}
}

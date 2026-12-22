// CAllocateVisitor::`scalar deleting destructor'(unsigned int) -- calls the implicit destructor 0x00C36690, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCAllocateVisitor@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C366A0, 30 bytes, thiscall `ret 4`.
// Identity: slot 1 of the vtable 0x012B50CC, whose slot 0 0x00C36260 is CAllocateVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive.
// Shape: /EHsc -- without it VC7.1 expands the destructor here (31 bytes).
#include "libpk/CAllocateVisitor.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the class's vtable and this row's leaf. File-local; never called.
void* MakeOne(const CAllocateVisitor& other)
{
    return new CAllocateVisitor(other);
}
}

// CPurgeOwnersVisitor::`scalar deleting destructor'(unsigned int) -- calls the implicit destructor 0x00C09B10, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCPurgeOwnersVisitor@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09B20, 30 bytes, thiscall `ret 4`.
// Identity: slot 1 of the vtable 0x012B1B70, whose slot 0 0x00C088C0 is CPurgeOwnersVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive.
// Shape: /EHsc -- without it VC7.1 expands the destructor here (31 bytes).
// Naming (kit C_BANK_CLASS_1): slot 0 takes the bank, class CStreamSoundBank (class table 0x012B25A8); it had a second name here before.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CSoundSystemVisitors.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the class's vtable and this row's leaf. File-local; never called.
void* MakeOne(const CPurgeOwnersVisitor& other)
{
    return new CPurgeOwnersVisitor(other);
}
}

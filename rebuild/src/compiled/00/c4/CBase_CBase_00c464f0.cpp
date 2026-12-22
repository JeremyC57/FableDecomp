// CRegionCopier::~CRegionCopier() -- implicit destructor: only the base vtable store is left
// Leaf: ??1CRegionCopier@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C464F0, 7 bytes, thiscall.
// Identity: called by the deleting destructor 0x00C46500, slot 1 of the vtable 0x012B7D58, whose slot 0 0x00C46360 is CRegionCopier::Visit. libpk has no PDB or RTTI; the class name is descriptive.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B7D50 is left.
#include "libpk/CRegionVisitors.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the class's vtable and this row's leaf. File-local; never called.
void* MakeOne(const CRegionCopier& other)
{
    return new CRegionCopier(other);
}
}

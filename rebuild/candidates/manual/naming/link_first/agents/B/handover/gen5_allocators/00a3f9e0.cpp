// CBBBSoundPhysicalAllocator::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCBBBSoundPhysicalAllocator@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3F9E0, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x0129D2A4, RTTI .?AVCBBBSoundPhysicalAllocator@@, the only RTTI class table that points here; no PDB has the class, the type descriptor names it.
//   RTTI bases: .?AVCAllocator@LHA@@.
// Shape: only LHA::CAllocator has a destructor body (inline, empty), so the one vftable store left is the root's, 0x0129D264; then the flag test and operator delete 0x00BFE9BC.
// Naming (2026-12-22, kit B_DELDTOR_2): the self was ??_GCAllocator@@UAEPAXI@Z, a name of the root class whose vftable the body stores.
// Model: the shared header classes. The file-local helper makes VC7.1 emit the class's vftable and this row's leaf; never called.
#include "engine/LHA_CAllocator.h"

namespace {
// Fidelity: scaffolding, not retail.
void* MakeOne()
{
    return new CBBBSoundPhysicalAllocator;
}
}

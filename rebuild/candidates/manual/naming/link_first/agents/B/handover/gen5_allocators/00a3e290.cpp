// LHA::CAllocator::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor
// Leaf: ??_GCAllocator@LHA@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E290, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x0129D264, RTTI .?AVCAllocator@LHA@@, the only RTTI class table that points here; no PDB lists the spelling, the FableWin.pdb type record has the class and its virtual destructor.
//   RTTI bases: none.
// Shape: the class's own empty inline destructor leaves its vftable store; then the flag test and operator delete 0x00BFE9BC.
// Naming (2026-12-22, kit B_DELDTOR_2): the self was ??_GCAllocator@@UAEPAXI@Z: the class without its namespace, a name three rows shared.
// Model: the shared header class. It is abstract, so the helper destroys one by a qualified call (the form of the landed 0x0067F560); never called.
#include "engine/LHA_CAllocator.h"

namespace {
// Fidelity: scaffolding, not retail.
void DestroyCAllocator(LHA::CAllocator* p)
{
    p->LHA::CAllocator::~CAllocator();
}
}

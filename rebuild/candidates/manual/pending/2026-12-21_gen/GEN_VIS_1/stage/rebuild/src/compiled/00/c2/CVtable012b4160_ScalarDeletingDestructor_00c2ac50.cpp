// CResourceWorldVisitor::`scalar deleting destructor'(unsigned int) -- the inline empty destructor (the class's vtable store), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCResourceWorldVisitor@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AC50, 31 bytes, thiscall `ret 4`.
// Identity: slot 1 of vtable 0x012B4160, whose slot 0 is _purecall: the abstract base of the visitors of CResourceWorld. libpk has no PDB or RTTI; the class name is descriptive.
// Naming (GEN5, 2026-12-22, kit GEN_VIS_1): the self was ??_GCVtable_012b4160@@UAEPAXI@Z.
#include "libpk/CResourceVisitors.h"   // descriptive libpk model

namespace {
// Fidelity: scaffolding, not retail: a visitor's destructor stores the base vtable, so this object emits that vtable and this row's leaf. File-local; never called.
void EmitVisitorDestructor(CAllocateEmitterVisitor* visitor)
{
    visitor->CAllocateEmitterVisitor::~CAllocateEmitterVisitor();
}
}

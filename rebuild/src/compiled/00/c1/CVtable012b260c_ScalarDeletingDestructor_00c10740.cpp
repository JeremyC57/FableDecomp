// CItemVisitor::`scalar deleting destructor'(unsigned int) -- the inline empty destructor (the class's vtable store), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCItemVisitor@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C10740, 31 bytes, thiscall `ret 4`.
// Identity: slot 1 of vtable 0x012B260C, whose slot 0 is _purecall: the abstract base of the three item visitors. libpk has no PDB or RTTI; the class name is descriptive.
// Naming (GEN5, 2026-12-22, kit GEN_HAND_2): the self was ??_GCVtable_012b260c@@UAEPAXI@Z.
#include "engine/CItemVisitor.h"   // descriptive libpk model

namespace {
// Fidelity: scaffolding, not retail: a visitor's destructor stores the base vtable, so this object emits that vtable and this row's leaf. File-local; never called.
void EmitVisitorDestructor(CCollectAllItems* visitor)
{
    visitor->CCollectAllItems::~CCollectAllItems();
}
}

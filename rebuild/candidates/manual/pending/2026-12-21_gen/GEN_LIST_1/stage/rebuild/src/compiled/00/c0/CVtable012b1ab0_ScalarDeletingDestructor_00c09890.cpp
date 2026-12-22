// CTypedListBase::`scalar deleting destructor'(unsigned int) -- the inline empty destructor (the class's vtable store), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCTypedListBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09890, 31 bytes, thiscall `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 4 of the root vtable 0x012B1AB0 (slots 0..3 _purecall), landed as CTypedListBase in libpk/PKCTRList.h.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ??_GCVtable_012b1ab0@@UAEPAXI@Z.
#include "libpk/PKCTRList.h"

namespace {
// Fidelity: scaffolding, not retail: the destructor stores the class's vtable, so this object emits that vtable and this row's leaf. File-local; never called.
void EmitListBase(CTypedListBase* list)
{
    list->CTypedListBase::~CTypedListBase();
}
}

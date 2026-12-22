// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ?ScalarDeletingDestructor_00c57d60@T@@QAEPAXI@Z
// Name: ScalarDeletingDestructor_00c57d60 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   Deleting destructor held only by the RTTI-less vftable at 0x012B8ED4 (slot 0); the table's landed class name CVtable_012b8ed4 is itself descriptive, so it is not name evidence; slot 4 is the inherited CSalOutput member, which names the base class only; class not determinable.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
struct T { void Dtor_00c577b0(); void* ScalarDeletingDestructor_00c57d60(unsigned flags); };
void __cdecl operator delete(void* p);
#include "engine/CodaMemory.h"   // 0x00C3C370 CodaFree (the GameCODA SDK Memory.obj name the target row defines; C linkage)
void* T::ScalarDeletingDestructor_00c57d60(unsigned flags) {
    this->Dtor_00c577b0();
    if (flags & 1) CodaFree(this);
    return this;
}
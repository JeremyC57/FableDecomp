// Leaf: ?ScalarDeletingDestructor_00c57440@T@@QAEPAXI@Z
// Name: ScalarDeletingDestructor_00c57440 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor held only by the RTTI-less vftable at 0x012B8E20 (slot 0); the landed class name on it, C3DAnimationUtil, is a propagated label (a real PDB class whose label sits on four different vftables), so it is not name evidence; class not determinable.
//   The class token T is a stand-in.
struct T { void Dtor_00c57410(); void* ScalarDeletingDestructor_00c57440(unsigned flags); };
void __cdecl operator delete(void* p);
#include "engine/CodaMemory.h"   // 0x00C3C370 CodaFree (the GameCODA SDK Memory.obj name the target row defines; C linkage)
void* T::ScalarDeletingDestructor_00c57440(unsigned flags) {
    this->Dtor_00c57410();
    if (flags & 1) CodaFree(this);
    return this;
}

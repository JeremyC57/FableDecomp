// Leaf: ?ScalarDeletingDestructor_00c19f20@T@@QAEPAXI@Z
// Name: ScalarDeletingDestructor_00c19f20 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor held only by the RTTI-less vftable at 0x012B2F88 (slot 1); the table's landed class name CVtable_012b2f98 is itself descriptive, so it is not name evidence; class not determinable.
//   The class token T is a stand-in; the landed CLandscapeBackgroundPatch was a label propagated across this body shape.
struct T { void Dtor_00c19f00(); void* ScalarDeletingDestructor_00c19f20(unsigned flags); };
void __cdecl operator delete(void* p);
void* T::ScalarDeletingDestructor_00c19f20(unsigned flags) {
    this->Dtor_00c19f00();
    if (flags & 1) ::operator delete(this);
    return this;
}

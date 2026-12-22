// Leaf: ?ScalarDeletingDestructor_00c34b00@T@@QAEPAXI@Z
// Name: ScalarDeletingDestructor_00c34b00 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor held only by the RTTI-less vftable at 0x012B4FBC (slot 11); the landed class name on it, CProfile, is a propagated label (a real PDB class without a vftable, whose constructor is 0x009F8C60), so it is not name evidence; class not determinable.
//   The class token T is a stand-in.
struct T { void Dtor_00c349c0(); void* ScalarDeletingDestructor_00c34b00(unsigned flags); };
void __cdecl operator delete(void* p);
void* T::ScalarDeletingDestructor_00c34b00(unsigned flags) {
    this->Dtor_00c349c0();
    if (flags & 1) ::operator delete(this);
    return this;
}

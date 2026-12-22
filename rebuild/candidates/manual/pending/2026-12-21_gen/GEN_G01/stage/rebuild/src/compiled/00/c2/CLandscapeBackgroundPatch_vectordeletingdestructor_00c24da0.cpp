// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ?ScalarDeletingDestructor_00c24da0@T@@QAEPAXI@Z
// Name: ScalarDeletingDestructor_00c24da0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   Deleting destructor held only by the RTTI-less vftable at 0x012B3BF8 (slot 4); the table's landed class name PKCTRKeyedList<CPooledResource> is itself descriptive, so it is not name evidence; class not determinable.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
struct T { void Dtor_00c24310(); void* ScalarDeletingDestructor_00c24da0(unsigned flags); };
void __cdecl operator delete(void* p);
void* T::ScalarDeletingDestructor_00c24da0(unsigned flags) {
    this->Dtor_00c24310();
    if (flags & 1) ::operator delete(this);
    return this;
}
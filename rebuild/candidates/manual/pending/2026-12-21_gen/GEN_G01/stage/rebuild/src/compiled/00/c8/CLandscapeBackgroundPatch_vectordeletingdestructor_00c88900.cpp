// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ?ScalarDeletingDestructor_00c88900@T@@QAEPAXI@Z
// Name: ScalarDeletingDestructor_00c88900 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   libvorbis 1.0.1 / libogg 1.1.1 sources searched: C only, no such member (a thiscall member of the COggVorbisStream block).
//   Deleting destructor held only by the RTTI-less vftable at 0x012BF1DC (slot 0); the table's landed class name CVtable_012bf1dc is itself descriptive, so it is not name evidence; class not determinable.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
struct T { void Dtor_00c88890(); void* ScalarDeletingDestructor_00c88900(unsigned flags); };
void __cdecl operator delete(void* p);
void* T::ScalarDeletingDestructor_00c88900(unsigned flags) {
    this->Dtor_00c88890();
    if (flags & 1) ::operator delete(this);
    return this;
}
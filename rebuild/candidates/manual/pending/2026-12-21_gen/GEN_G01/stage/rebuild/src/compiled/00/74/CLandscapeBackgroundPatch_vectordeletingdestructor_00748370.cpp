// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ?ScalarDeletingDestructor_00748370@T@@QAEPAXI@Z
// Name: ScalarDeletingDestructor_00748370 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor; no reference found by gtable.py; class not determinable. It calls ~CBaseIntelligentPointer on this, as 40 other deleting destructors do: ??_G of that class and of its one-member wrappers compile alike.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
struct T { void Dtor_00a01c10(); void* ScalarDeletingDestructor_00748370(unsigned flags); };
void __cdecl operator delete(void* p);
void* T::ScalarDeletingDestructor_00748370(unsigned flags) {
    this->Dtor_00a01c10();
    if (flags & 1) ::operator delete(this);
    return this;
}
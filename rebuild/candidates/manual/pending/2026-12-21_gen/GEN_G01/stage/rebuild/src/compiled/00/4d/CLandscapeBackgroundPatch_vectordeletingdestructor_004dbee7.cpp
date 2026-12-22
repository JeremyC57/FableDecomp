#pragma optimize("s",on)
// Leaf: ?ScalarDeletingDestructor_004dbee7@T@@QAEPAXI@Z
// Name: ScalarDeletingDestructor_004dbee7 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor; no reference found by gtable.py; class not determinable.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// vector deleting destructor whose deallocator is the engine free helper (0x00bfe9bc),
// cleaned with `pop ecx` (size peephole). __fastcall this=ecx, flags=stack (ret 4).
struct T { void Dtor_004d799a(); void* ScalarDeletingDestructor_004dbee7(unsigned flags); };
void operator delete(void*);
void* T::ScalarDeletingDestructor_004dbee7(unsigned flags) {
    this->Dtor_004d799a();
    if (flags & 1) operator delete(this);
    return this;
}
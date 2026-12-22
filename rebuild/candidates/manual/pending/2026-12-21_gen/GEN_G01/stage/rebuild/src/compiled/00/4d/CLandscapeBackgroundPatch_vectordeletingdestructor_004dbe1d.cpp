#pragma optimize("s", on)
// Leaf: ?ScalarDeletingDestructor_004dbe1d@@YIPAXPAXHI@Z
// Name: ScalarDeletingDestructor_004dbe1d is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor; no reference found by gtable.py; class not determinable.
extern void __fastcall AutoTinyScalarDestructor_004d78ed(void* self);
void* __fastcall ScalarDeletingDestructor_004dbe1d(void* self, int, unsigned int flags)
{
    AutoTinyScalarDestructor_004d78ed(self);
    if (flags & 1)
        operator delete(self);
    return self;
}
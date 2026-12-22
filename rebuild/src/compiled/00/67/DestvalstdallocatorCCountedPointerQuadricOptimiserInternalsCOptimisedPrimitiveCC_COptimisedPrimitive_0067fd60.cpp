// _Dest_val body inlined into a vector deleting destructor: release the counted-pointer
// Leaf: ?ScalarDeletingDestructor_0067fd60@Slot@@QAEPAXI@Z
// Name: ScalarDeletingDestructor_0067fd60 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor; no reference found by gtable.py; class not determinable.
//   The class token Slot is a pre-existing stand-in, kept because renaming it would move other symbols.
// slot, clear both words, then optionally free the object itself.
// __fastcall this=ecx, flags=stack (ret 4).
struct Owner;
struct Info {
    long rc;
    void (__fastcall *release)(Owner* self);
    Owner* owner;
};
struct Slot {
    void* p;
    Info* info;
    void* ScalarDeletingDestructor_0067fd60(unsigned flags);
};
void operator delete(void*);   // 0x00bfe9bc
void* Slot::ScalarDeletingDestructor_0067fd60(unsigned flags) {
    if (this->info) {
        --this->info->rc;
        if (this->info->rc == 0) {
            this->info->release(this->info->owner);
            operator delete(this->info);
        }
    }
    this->p = 0;
    this->info = 0;
    if (flags & 1) operator delete(this);
    return this;
}
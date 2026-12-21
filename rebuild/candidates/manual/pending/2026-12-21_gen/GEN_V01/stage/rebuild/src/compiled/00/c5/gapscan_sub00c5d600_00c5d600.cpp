// Leaf: ?ForwardToVirtual_00c5d600@T@@QAEXXZ
// Name: ForwardToVirtual_00c5d600 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ForwardToVirtual) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Non-virtual member whose entire body calls one of its own virtuals; VC7.1
// tail-jumps through the vtable (slot 5). __fastcall this=ecx.
struct T {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void Target();
    void ForwardToVirtual_00c5d600();
};
void T::ForwardToVirtual_00c5d600() { this->Target(); }
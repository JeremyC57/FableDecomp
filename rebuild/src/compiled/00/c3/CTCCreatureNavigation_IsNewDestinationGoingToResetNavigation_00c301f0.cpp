// Forward to vtable slot 8 of the sub-object pointer at this+0x4, passing
// Leaf: ?ForwardToMemberVirtual_00c301f0@T@@QAEXH@Z
// Name: ForwardToMemberVirtual_00c301f0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ForwardToMemberVirtual) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// `this` and the stack argument. __fastcall this=ecx (ret 4).
#pragma pack(push,1)
struct T;
struct Sub {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void Do(T* p, int a);
};
struct T {
    char pad_0[0x4];
    Sub* sub;
    void ForwardToMemberVirtual_00c301f0(int a);
};
#pragma pack(pop)
void T::ForwardToMemberVirtual_00c301f0(int a) { this->sub->Do(this, a); }
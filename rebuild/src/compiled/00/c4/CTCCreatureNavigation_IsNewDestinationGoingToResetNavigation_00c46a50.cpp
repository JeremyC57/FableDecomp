// Forward to vtable slot 5 of the sub-object pointer at this+0x4, passing
// Leaf: ?Add_00c46a50@T@@QAEXH@Z
// Name: Add_00c46a50 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Add) says what the body does. descriptive_names.tsv basis generated:link-only:template=PKCTRList::Add; later evidence replaces it.
//   The body is an instance of PKCTRList<T>::Add (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 00c46a70 agree_descriptive PKCTRList<struct SRegionNode>.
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
    virtual void Do(T* p, int a);
};
struct T {
    char pad_0[0x4];
    Sub* sub;
    void Add_00c46a50(int a);
};
#pragma pack(pop)
void T::Add_00c46a50(int a) { this->sub->Do(this, a); }
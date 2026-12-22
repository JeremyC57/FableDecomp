// Leaf: ?MorphToTree_00c46a00@T@@QAEXXZ
// Name: MorphToTree_00c46a00 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (MorphToTree) says what the body does. descriptive_names.tsv basis generated:link-only:template=PKCTRList::MorphToTree; later evidence replaces it.
//   The body is an instance of PKCTRList<T>::MorphToTree (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 00c46a70 agree_descriptive PKCTRList<struct SRegionNode>.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Forward to vtable slot 3 of the sub-object pointer at this+0x4, passing
// `this` as the argument. __fastcall this=ecx.
#pragma pack(push,1)
struct T;
struct Sub {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void Do(T* p);
};
struct T {
    char pad_0[0x4];
    Sub* sub;
    void MorphToTree_00c46a00();
};
#pragma pack(pop)
void T::MorphToTree_00c46a00() { this->sub->Do(this); }
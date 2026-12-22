// Leaf: ?MorphToArray_00c151a0@T@@QAEXXZ
// Name: MorphToArray_00c151a0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (MorphToArray) says what the body does. descriptive_names.tsv basis generated:link-only:template=PKCTRList::MorphToArray; later evidence replaces it.
//   The body is an instance of PKCTRList<T>::MorphToArray (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 00c15160 agree_descriptive PKCTRList<class CEventScript>.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Forward to vtable slot 2 of the sub-object pointer at this+0x4, passing
// `this` as the argument. __fastcall this=ecx.
#pragma pack(push,1)
struct T;
struct Sub {
    virtual void slot0();
    virtual void slot1();
    virtual void Do(T* p);
};
struct T {
    char pad_0[0x4];
    Sub* sub;
    void MorphToArray_00c151a0();
};
#pragma pack(pop)
void T::MorphToArray_00c151a0() { this->sub->Do(this); }
// Leaf: ?Find_00c151c0@T@@QAE_NPAX@Z
// Name: Find_00c151c0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Find) says what the body does. descriptive_names.tsv basis generated:link-only:template=PKCTRList::Find; later evidence replaces it.
//   The body is an instance of PKCTRList<T>::Find (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 00c15160 agree_descriptive PKCTRList<class CEventScript>.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Forward to a virtual (vtable slot 7) on the sub-object at this+4, passing `this`
// through as the first argument. __fastcall this=ecx, arg=stack (ret 4).
struct T;
struct Sub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual bool Check(T* owner, void* arg);   // slot 7 -> call [edx+0x1c]
};
struct T {
    void* pad0;
    Sub* sub;
    bool Find_00c151c0(void* arg);
};
bool T::Find_00c151c0(void* arg) {
    return this->sub->Check(this, arg);
}
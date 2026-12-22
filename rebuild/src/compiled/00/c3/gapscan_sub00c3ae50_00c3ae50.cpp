// Leaf: ?ForwardToMemberVirtual_00c3ae50@T@@QAEXPAH@Z
// Name: ForwardToMemberVirtual_00c3ae50 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ForwardToMemberVirtual) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Tail-forward to vtable slot 0 of the sub-object pointer at this+0x4,
// passing the DEREFERENCED stack argument (VC7.1 rewrites the incoming arg
// slot and `jmp`s). __fastcall this=ecx.
#pragma pack(push,1)
struct Sub {
    virtual void Do(int v);
};
struct T {
    char pad_0[0x4];
    Sub* sub;
    void ForwardToMemberVirtual_00c3ae50(int* p);
};
#pragma pack(pop)
void T::ForwardToMemberVirtual_00c3ae50(int* p) { this->sub->Do(*p); }
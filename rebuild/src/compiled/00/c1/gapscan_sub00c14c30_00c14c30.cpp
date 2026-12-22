// Leaf: ?ForwardToMember_00c14c30@T@@QAEXXZ
// Name: ForwardToMember_00c14c30 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ForwardToMember) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Forwarder to a member of the sub-object pointer at this+0x4. VC7.1 tail-calls
// a void member->void member forward, so retail is `mov ecx,[ecx+d]; jmp rel32`.
#pragma pack(push,1)
struct Sub { void Run_00c088d0(); };
struct T {
    char pad[0x4];
    Sub* sub;
    void ForwardToMember_00c14c30();
};
#pragma pack(pop)
void T::ForwardToMember_00c14c30() { this->sub->Run_00c088d0(); }
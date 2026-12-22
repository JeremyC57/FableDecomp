// Leaf: ?SetIntMember_00c41310@T@@QAEXH@Z
// Name: SetIntMember_00c41310 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (SetIntMember) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Member setter at this+0x1cc: one stack arg, `ret 4`. __fastcall this=ecx.
#pragma pack(push,1)
struct T {
    char pad[0x1cc];
    int field;
    void SetIntMember_00c41310(int value);
};
#pragma pack(pop)
void T::SetIntMember_00c41310(int value) { this->field = value; }
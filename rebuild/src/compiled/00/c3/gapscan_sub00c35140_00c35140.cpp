// Leaf: ?GetIntMember_00c35140@T@@QAEHHH@Z
// Name: GetIntMember_00c35140 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (GetIntMember) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Member getter at this+0x4. __fastcall this=ecx. pack(1) keeps the field at
// the retail byte offset (natural alignment would shift an odd one).
#pragma pack(push,1)
struct T {
    char pad[0x4];
    int field;
    int GetIntMember_00c35140(int a0, int a1);
};
#pragma pack(pop)
int T::GetIntMember_00c35140(int a0, int a1) { return this->field; }
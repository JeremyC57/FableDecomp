// Leaf: ?GetCharMember_00697200@T@@QAEDXZ
// Name: GetCharMember_00697200 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (GetCharMember) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Member getter at this+0xb1. __fastcall this=ecx. pack(1) keeps the field at
// the retail byte offset (natural alignment would shift an odd one).
#pragma pack(push,1)
struct T {
    char pad[0xb1];
    char field;
    char GetCharMember_00697200();
};
#pragma pack(pop)
char T::GetCharMember_00697200() { return this->field; }
// Leaf: ?SetCharMember_009fd130@T@@QAEXD@Z
// Name: SetCharMember_009fd130 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (SetCharMember) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Byte-member setter at this+0x27c from a stack arg. __fastcall this=ecx (ret 4).
#pragma pack(push,1)
struct T {
    char pad[0x27c];
    char field;
    void SetCharMember_009fd130(char value);
};
#pragma pack(pop)
void T::SetCharMember_009fd130(char value) { this->field = value; }
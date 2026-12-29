// Leaf: ?GetIntMember_0048544c@T@@QAEHXZ
// Name: GetIntMember_0048544c is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (GetIntMember) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Member getter at this+0x60. __fastcall this=ecx. pack(1) keeps the field at
// the retail byte offset (natural alignment would shift an odd one).
// Size mode: 0x0048544C is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#pragma pack(push,1)
struct T {
    char pad[0x60];
    int field;
    int GetIntMember_0048544c();
};
#pragma pack(pop)
int T::GetIntMember_0048544c() { return this->field; }
// Leaf: ?GetMemberAddress_00c1fde0@T@@QAEPAUSub@@XZ
// Name: GetMemberAddress_00c1fde0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (GetMemberAddress) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Address-of-member accessor (`lea`) at this+0x18. __fastcall this=ecx.
#pragma pack(push,1)
struct Sub { int dummy; };
struct T {
    char pad[0x18];
    Sub field;
    Sub* GetMemberAddress_00c1fde0();
};
#pragma pack(pop)
Sub* T::GetMemberAddress_00c1fde0() { return &this->field; }
// Leaf: ?CompareMembersGreaterEqual_00c48df0@T@@QAEHXZ
// Name: CompareMembersGreaterEqual_00c48df0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (CompareMembersGreaterEqual) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// `return this->[0xc] >= this->[0x4];` (unsigned: cmp / sbb / inc).
#pragma pack(push,1)
struct T {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0x4];
    unsigned int f_c;
    int CompareMembersGreaterEqual_00c48df0();
};
#pragma pack(pop)
int T::CompareMembersGreaterEqual_00c48df0() { return this->f_c >= this->f_4; }
// Leaf: ?IsMemberNotNull_00c3a2f0@T@@QAE_NXZ
// Name: IsMemberNotNull_00c3a2f0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (IsMemberNotNull) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// `return this->ptr != 0;` (xor/test/setne). __fastcall this=ecx.
#pragma pack(push,1)
struct T {
    char pad_0[0x10];
    int ptr;
    bool IsMemberNotNull_00c3a2f0();
};
#pragma pack(pop)
bool T::IsMemberNotNull_00c3a2f0() { return this->ptr != 0; }
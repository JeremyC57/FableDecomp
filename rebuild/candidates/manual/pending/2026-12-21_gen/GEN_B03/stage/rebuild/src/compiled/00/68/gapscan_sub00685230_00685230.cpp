// Leaf: ?IsMemberNull_00685230@T@@QAE_NXZ
// Name: IsMemberNull_00685230 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (IsMemberNull) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// `return this->ptr == 0;` (xor/test/sete). __fastcall this=ecx.
#pragma pack(push,1)
struct T {
    int ptr;
    bool IsMemberNull_00685230();
};
#pragma pack(pop)
bool T::IsMemberNull_00685230() { return this->ptr == 0; }
// Leaf: ?GetOffsetPointer_004a8430@T@@QAEPADXZ
// Name: GetOffsetPointer_004a8430 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (GetOffsetPointer) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// `return this->[0x0] + 0x4;` -- member pointer advanced by a constant.
#pragma pack(push,1)
struct T {
    char* ptr;
    char* GetOffsetPointer_004a8430();
};
#pragma pack(pop)
char* T::GetOffsetPointer_004a8430() { return this->ptr + 0x4; }
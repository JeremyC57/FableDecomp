// Leaf: ?GetOffsetPointer_00578e1c@T@@QAEPADXZ
// Name: GetOffsetPointer_00578e1c is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (GetOffsetPointer) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// `return this->[0x0] + 0x10;` -- member pointer advanced by a constant.
// Size mode: 0x00578E1C is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#pragma pack(push,1)
struct T {
    char* ptr;
    char* GetOffsetPointer_00578e1c();
};
#pragma pack(pop)
char* T::GetOffsetPointer_00578e1c() { return this->ptr + 0x10; }
// Leaf: ?ZeroMembers_00750b30@T@@QAEPAU1@H@Z
// Name: ZeroMembers_00750b30 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ZeroMembers) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Zero the first 1 dword members and return `this`. __fastcall this=ecx.
#pragma pack(push,1)
struct T {
    int f0;
    T* ZeroMembers_00750b30(int a0);
};
#pragma pack(pop)
T* T::ZeroMembers_00750b30(int a0) {
    this->f0 = 0;
    return this;
}
// Leaf: ?ZeroMembers_00c42a60@T@@QAEPAU1@XZ
// Name: ZeroMembers_00c42a60 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ZeroMembers) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?Init@T@@QAEPAU1@XZ was a shared catalog label, also
//   defined at 0x00640040. Callers resolve through the alias table: they keep their spelling (??0CPlaybackEntry@@QAE@XZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Zero the first 3 dword members and return `this`. __fastcall this=ecx.
#pragma pack(push,1)
struct T {
    int f0;
    int f1;
    int f2;
    T* ZeroMembers_00c42a60();
};
#pragma pack(pop)
T* T::ZeroMembers_00c42a60() {
    this->f0 = 0;
    this->f1 = 0;
    this->f2 = 0;
    return this;
}
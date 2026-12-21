// Leaf: ?StoreMembersReturnThis_00c1ee00@T@@QAEPAU1@HH@Z
// Name: StoreMembersReturnThis_00c1ee00 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (StoreMembersReturnThis) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?Init@T@@QAEPAU1@HH@Z was a shared catalog label, also
//   defined at 0x0045036F, 0x0074F4B0, 0x00C2D0C0, 0x00C38330, 0x00F285C0, 0x00F28E00 and 2 more. Callers resolve through the alias table: they keep their spelling (??0CItemAction@@QAE@PAUCItemDispatcher@@PAUCListItem@@@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Store both stack arguments at this+0 / this+4 and return `this`.
// __fastcall this=ecx (ret 8).
struct T {
    int first;
    int second;
    T* StoreMembersReturnThis_00c1ee00(int a, int b);
};
T* T::StoreMembersReturnThis_00c1ee00(int a, int b) {
    this->first = a;
    this->second = b;
    return this;
}
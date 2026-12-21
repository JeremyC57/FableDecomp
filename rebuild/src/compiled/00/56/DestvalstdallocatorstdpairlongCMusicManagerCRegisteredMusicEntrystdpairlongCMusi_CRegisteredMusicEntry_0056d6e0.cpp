// Leaf: ?DestroyPairMembers_0056d6e0@Pair@@QAEXXZ
// Name: DestroyPairMembers_0056d6e0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (DestroyPairMembers) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   The class token Pair is a pre-existing stand-in, kept because renaming it would move other symbols.
// std::pair _Dest_val: release the second member, then tail-call the first
// (this+0x24 and this+0x28). __fastcall this=ecx. pack(1) pins the offsets.
#pragma pack(push,1)
struct Part { void Release_0056cf20(); };
struct Pair {
    char lead[0x24];
    Part first;
    char pad[0x3];
    Part second;
    void DestroyPairMembers_0056d6e0();
};
#pragma pack(pop)
void Pair::DestroyPairMembers_0056d6e0() {
    this->second.Release_0056cf20();
    this->first.Release_0056cf20();
}
// Member getter at this+0x0. __fastcall this=ecx. pack(1) keeps the field at
// Leaf: ?GetIntMember_00c2d0f0@T@@QAEHXZ
// Name: GetIntMember_00c2d0f0 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (GetIntMember) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?Get@T@@QAEHXZ was a shared catalog label, also
//   defined at 0x00405730, 0x0040D870, 0x00415AE0, 0x00434950, 0x00437460, 0x0049D210 and 81 more. Callers resolve through the alias table: they keep their spelling (?GetTime@CClock@@QBEKXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// the retail byte offset (natural alignment would shift an odd one).
#pragma pack(push,1)
struct T {
    int field;
    int GetIntMember_00c2d0f0();
};
#pragma pack(pop)
int T::GetIntMember_00c2d0f0() { return this->field; }
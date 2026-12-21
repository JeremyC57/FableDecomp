// Leaf: ?GetIntMember_0040d870@T@@QAEHXZ
// Name: GetIntMember_0040d870 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (GetIntMember) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?Get@T@@QAEHXZ was a shared catalog label, also
//   defined at 0x00405730, 0x00415AE0, 0x00434950, 0x00437460, 0x0049D210, 0x004DE73E and 81 more. Callers resolve through the alias table: they keep their spelling (?true_value@CRendererPtr@@QBEXXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Member getter at this+0x0. __fastcall this=ecx. pack(1) keeps the field at
// the retail byte offset (natural alignment would shift an odd one).
#pragma pack(push,1)
struct T {
    int field;
    int GetIntMember_0040d870();
};
#pragma pack(pop)
int T::GetIntMember_0040d870() { return this->field; }
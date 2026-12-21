// Leaf: ?GetIntMember_004fae90@T@@QAEHXZ
// Name: GetIntMember_004fae90 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (GetIntMember) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   Weak hint (unproven, not a witness; owner 2026-12-21 "Yes to both": it no longer blocks a created name): FableWin.pdb object order (pos match, size equal: None) puts ?GetMapInfo@CWorldMap@@QBEABVCMapInfo@@J@Z at this position, world_map.obj[004fab10..004fb150 gap8].
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Member getter at this+0x0. __fastcall this=ecx. pack(1) keeps the field at
// the retail byte offset (natural alignment would shift an odd one).
#pragma pack(push,1)
struct T {
    int field;
    int GetIntMember_004fae90();
};
#pragma pack(pop)
int T::GetIntMember_004fae90() { return this->field; }
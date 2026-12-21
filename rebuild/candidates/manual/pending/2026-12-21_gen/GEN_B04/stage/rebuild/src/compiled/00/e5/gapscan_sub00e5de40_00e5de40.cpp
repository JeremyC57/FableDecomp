// Leaf: ?GetIntMember_00e5de40@T@@QAEHXZ
// Name: GetIntMember_00e5de40 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (GetIntMember) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   Weak hint (unproven, not a witness; owner 2026-12-21 "Yes to both": it no longer blocks a created name): Ego_r.pdb object order (pos match, size equal: False) puts ?GetHenchmanTypeFromString@CV_BodyGuardScript@NScript@@QAEJABVCCharString@@@Z at this position, register_scripts.ob.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at
// the retail byte offset (natural alignment would shift an odd one).
#pragma pack(push,1)
struct T {
    char pad[0x14];
    int field;
    int GetIntMember_00e5de40();
};
#pragma pack(pop)
int T::GetIntMember_00e5de40() { return this->field; }
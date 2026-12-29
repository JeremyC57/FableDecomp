// Leaf: ?GetCharMember_0048db08@T@@QAEDXZ
// Name: GetCharMember_0048db08 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (GetCharMember) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   Weak hint (unproven, not a witness; owner 2026-12-21 "Yes to both": it no longer blocks a created name): FableWin.pdb object order (pos match, size equal: None) puts ?ProcessEmbeddedHighlightTags@CSubtitleRenderer@@AAEXXZ at this position, subtitle_renderer.obj[0048daa2..0048dc.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Member getter at this+0xd. __fastcall this=ecx. pack(1) keeps the field at
// the retail byte offset (natural alignment would shift an odd one).
// Size mode: 0x0048DB08 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#pragma pack(push,1)
struct T {
    char pad[0xd];
    char field;
    char GetCharMember_0048db08();
};
#pragma pack(pop)
char T::GetCharMember_0048db08() { return this->field; }
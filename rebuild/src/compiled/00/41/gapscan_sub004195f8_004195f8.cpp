// Leaf: ?StoreMemberReturnThis_004195f8@T@@QAEPAU1@HH@Z
// Name: StoreMemberReturnThis_004195f8 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (StoreMemberReturnThis) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Store the SECOND stack argument at this+0 and return `this`; the first is
// unused. __fastcall this=ecx (ret 8).
// Size mode: 0x004195F8 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
struct T {
    int field;
    T* StoreMemberReturnThis_004195f8(int unused, int value);
};
T* T::StoreMemberReturnThis_004195f8(int unused, int value) { this->field = value; return this; }
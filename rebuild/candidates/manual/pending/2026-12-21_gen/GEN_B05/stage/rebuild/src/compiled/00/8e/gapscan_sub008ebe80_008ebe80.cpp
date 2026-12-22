// Leaf: ?Construct_008ebe80@T@@QAEPAU1@H@Z
// Name: Construct_008ebe80 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Construct) says what the body does. descriptive_names.tsv basis generated:link-only:template=_Vector_base::_Vector_base; later evidence replaces it.
//   The body is an instance of _Vector_base<T>::_Vector_base (masked bytes equal to its named rows); T not determinable.
//   Weak hint (unproven, not a witness; owner 2026-12-21 "Yes to both": it no longer blocks a created name): PDB object order: egor:pos:??$_Cons_val@V?$allocator@VCHoverState@CModeHoverBase@NCreatureMode@@@std@@VCHoverState@CModeHoverBase@NCreatur.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Zero the first 3 dword members and return `this`. __fastcall this=ecx.
#pragma pack(push,1)
struct T {
    int f0;
    int f1;
    int f2;
    T* Construct_008ebe80(int a0);
};
#pragma pack(pop)
T* T::Construct_008ebe80(int a0) {
    this->f0 = 0;
    this->f1 = 0;
    this->f2 = 0;
    return this;
}
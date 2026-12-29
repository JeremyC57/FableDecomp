// Leaf: ?Construct_004db70f@T@@QAEPAU1@H@Z
// Name: Construct_004db70f is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Construct) says what the body does. descriptive_names.tsv basis generated:link-only:template=_Vector_base::_Vector_base; later evidence replaces it.
//   The body is an instance of _Vector_base<T>::_Vector_base (masked bytes equal to its named rows); T not determinable.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Zero the first 3 dword members and return `this`. __fastcall this=ecx.
// Size mode: 0x004DB70F is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#pragma pack(push,1)
struct T {
    int f0;
    int f1;
    int f2;
    T* Construct_004db70f(int a0);
};
#pragma pack(pop)
T* T::Construct_004db70f(int a0) {
    this->f0 = 0;
    this->f1 = 0;
    this->f2 = 0;
    return this;
}
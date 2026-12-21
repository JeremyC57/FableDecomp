// Leaf: ?DoNothing_009f77a0@T@@QAEXXZ
// Name: DoNothing_009f77a0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (DoNothing) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Empty member function from an unoptimised TU: retail keeps the frame and
// the `this` spill. Needs `#pragma optimize("",off)`, which the verifier's
// pragma sweep supplies. __fastcall this=ecx.
#pragma optimize("",off)
struct T { void DoNothing_009f77a0(); };
void T::DoNothing_009f77a0() {}
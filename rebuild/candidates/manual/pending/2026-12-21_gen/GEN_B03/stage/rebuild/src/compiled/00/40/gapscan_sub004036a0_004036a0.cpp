// Leaf: ?DoNothing_004036a0@T@@QAEXXZ
// Name: DoNothing_004036a0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (DoNothing) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// T::Hook() -- empty member hook (a do-nothing virtual override)
// Retail: Fable.exe (TLC, VC7.1) @ 0x004036A0, 1 byte. Callees: none.
//
// A single `ret`. This is the body the linker gives every member that does nothing: default virtual
// hooks such as OnPreDeviceReset, empty Update overrides and the like all share it. Which of them this
// particular address serves is decided by the vtables that point at it.
//
// Matching: `this` in ecx is unused; any empty member compiles to a lone `ret`.
struct T { void DoNothing_004036a0(); };
void T::DoNothing_004036a0() {}

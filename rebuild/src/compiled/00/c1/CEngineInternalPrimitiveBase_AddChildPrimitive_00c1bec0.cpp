// Leaf: ?ReturnConstant_00c1bec0@T@@QAEHH@Z
// Name: ReturnConstant_00c1bec0 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ReturnConstant) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?Get@T@@QAEHH@Z was a shared catalog label, also
//   defined at 0x00C1E210, 0x00C266D0, 0x00C34B20, 0x00C35150, 0x00C37AC0, 0x00CA8880 and 2 more. Callers resolve through the alias table: they keep their spelling (?Find@CTarget_00c10c10@@QAEPAXPAX@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// Constant-return member: returns -1. __fastcall this=ecx.
struct T { int ReturnConstant_00c1bec0(int a0); };
int T::ReturnConstant_00c1bec0(int a0) { return -1; }
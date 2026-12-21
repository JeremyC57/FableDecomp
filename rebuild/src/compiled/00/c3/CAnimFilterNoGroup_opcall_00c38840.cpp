// Leaf: ?IsMemberNull_00c38840@@YI_NPAUS@@PAX@Z
// Name: IsMemberNull_00c38840 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (IsMemberNull) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?op_call@@YI_NPAUS@@PAX@Z was a shared catalog label, also
//   defined at 0x00C38830. Callers resolve through the alias table: they keep their spelling (?IsIdle@CInstance@@QAE_NXZ; ?IsIdle@CInstance@@QBE_NXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
struct S { char pad[0xF8]; void* fF8; };
bool __fastcall IsMemberNull_00c38840(S* self, void* entry){ (void)entry; return self->fF8 == 0; }
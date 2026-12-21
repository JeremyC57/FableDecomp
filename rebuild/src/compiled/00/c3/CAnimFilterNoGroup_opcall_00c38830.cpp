// Leaf: ?IsMemberEqualConstant_00c38830@@YI_NPAUS@@PAX@Z
// Name: IsMemberEqualConstant_00c38830 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (IsMemberEqualConstant) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?op_call@@YI_NPAUS@@PAX@Z was a shared catalog label, also
//   defined at 0x00C38840. Callers resolve through the alias table: they keep their spelling (?IsFinished@CInstance@@QBE_NXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
struct S { char pad[0xF8]; int fF8; };
bool __fastcall IsMemberEqualConstant_00c38830(S* self, void* e){ (void)e; return self->fF8 == 6; }
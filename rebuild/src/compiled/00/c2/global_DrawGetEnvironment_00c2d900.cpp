int __fastcall GetIntMember_00c2d900(const unsigned char* self)
// Leaf: ?GetIntMember_00c2d900@@YIHPBE@Z
// Name: GetIntMember_00c2d900 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (GetIntMember) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?DrawGetEnvironment@@YIHPBE@Z was a shared catalog label, also
//   defined at 0x00C38870, 0x00C38880, 0x00C38890, 0x00C42AC0, 0x00C4C010, 0x00C4C020. Callers resolve through the alias table: they keep their spelling (?GetLoopStart@CAudioFormat@@QBEKXZ; ?GetLoopStart@CSampleInfo@@QBEKXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
{
    return *reinterpret_cast<const int*>(self + 4);
}
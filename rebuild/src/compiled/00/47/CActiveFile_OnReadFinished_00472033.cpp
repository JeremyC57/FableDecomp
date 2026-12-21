// Free-function forwarder VC7.1 tail-calls (`jmp rel32`): same signature, no cleanup.
// Leaf: _ForwardCall_00472033
// Name: ForwardCall_00472033 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ForwardCall) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self _Forward was a shared catalog label, also
//   defined at 0x004453E0, 0x004AE2F0, 0x004DA6F7, 0x0051D2D0, 0x00558B00, 0x0058A724 and 35 more. Callers resolve through the alias table: they keep their spelling (?COpinionDeedReactionDef_Member_dtor@@YIXPAUCOpinionDeedReactionDef_Member@@@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   Rejected name evidence (PB1 review 2026-12-21, cheaper edit; owner "Yes to both"): Dinkumware map proposal (never retail STLport) and no binder proves an STLport spelling: cheaper edit. Evidence seen: map 7eef ?_Tidy@?$vector@MV?$allocator@M@std@@@std@@IAEXXZ|P1a|ref | pdb-set proposal ?_Tidy@?$vector@MV?$allocator@M@std@@@std@@IAEXXZ | map d1bd ?_Tidy@?$vector@MV?$allocator@M@std@@@std@@IAEXXZ|P1a|ref | pdb-set proposal ?_Tidy@?$vector@MV?$allocator@M@std@@@std@@IAEXXZ.
extern "C" void ForwardTarget_00472038();
extern "C" void ForwardCall_00472033() { ForwardTarget_00472038(); }
// Free-function forwarder VC7.1 tail-calls (`jmp rel32`): same signature, no cleanup.
// Leaf: _ForwardCall_00c27540
// Name: ForwardCall_00c27540 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ForwardCall) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self _Forward was a shared catalog label, also
//   defined at 0x004453E0, 0x00472033, 0x004AE2F0, 0x004DA6F7, 0x0051D2D0, 0x00558B00 and 35 more. Callers resolve through the alias table: they keep their spelling (?Apply@CEntry@@QAEXPAUCEntryOwner_00c12000@@@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   Rejected name evidence (PB1 review 2026-12-21, cheaper edit; owner "Yes to both"): no PDB / map name and no binder spelling in a PDB set or STLport: cheaper edit. Evidence seen: -.
extern "C" void ForwardTarget_00c271e0();
extern "C" void ForwardCall_00c27540() { ForwardTarget_00c271e0(); }
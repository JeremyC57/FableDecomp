# FableWin inline flag of NScript entity-script `Alloc`s (2026-12-06, Account A)

`llvm-pdbutil dump -symbols` of FableWin.pdb (repacked with `lane_tools/anniv/repack4k.py`), the first `flags =` line after each
`S_GPROC32 NScript::...::Alloc` (the S_FRAMEPROC flags):
- nested entity-script classes (`NScript::<Script>::<Entity>::Alloc`): 581 of 581 `has eh | marked inline`;
- level-script classes (`NScript::<Script>::Alloc`): 157 of 157 `has eh | marked inline` (the SCRIPT_ALLOC_FORM.tsv evidence).
BEH3 b3's four: CV_BodyGuardScript::CBodyGuard, CQ_OrchardFarmRaidScript::CTeamSpawn, CQ_TraderEscortScript::CDarkwoodTrader,
CQ_MinionCampScript::CBriarRose: each `has eh | marked inline`.
Ruling: nested entity-script Allocs take the in-class form (AUTH30 R2 / nf88), as level-script Allocs do. The landed out-of-line nested
Alloc rows (BEH3 counts 595) move to that form by the same evidence: open follow-up, with the 70 level-script rows.

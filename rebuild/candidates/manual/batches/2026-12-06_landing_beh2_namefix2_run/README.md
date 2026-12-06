# BEH2 namefix2 run: two NCreatureMode ctor overloads respelt (2026-12-06, Account A)

0x008AC3C0 -> `??0CModeSitFloor@NCreatureMode@@QAE@AAVCThing@@ABVCCharString@@@Z` and 0x008C7C00 ->
`??0CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@QAE@AAVCThing@@0@Z` (with binder 0x008C7600). Renames inside row-local models;
leaves raw-equal to HEAD; strict HEADER_POLICY at HEAD and after (not worse). Table: delete `??_7CModeSitFloor@@6B@` (no landed object
emits it now), replace the IceTroll ctor spelling.
land_check: pre OK; land 3 / 0 held, multi-target 22 -> 22; pk 0 NEQ; rename OK; witness 0 of 3 missing, control 2 of 2.
**Tracker:** the two ctor moves happened (split_fixable / split_unknown -> agree_pdb). The third expected move (vftable 0x01267BBC
split_fixable -> agree_pdb) did not: after this run's delete, the address is still split by a different, older binding,
`??_7CModeSitListen@@6B@` witnessed by landed row 0x0090F830 (queued in NAME_FIXES_QUEUE as `PRIORITY beh2`). Not caused by this run.
Definer note: 0x0093B1D0's object keeps its in-class (pick-any COMDAT) copy of the SitFloor CCharString ctor that 0x008AC3C0 now defines
out of line (2026-11-20 pick-any rule).

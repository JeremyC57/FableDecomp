# C32W in-place unit h13_isvalid: CScriptGameResourceObjectScriptedThingBase::IsValid

Ruling R-LNK2005-HEADER (coordinator, 2026-12-11: port). Form: BRIEF_FIX1 in-place unit. `orig/` = HEAD source and test;
`head/` = HEAD payload (recheck.py at the worktree), `paths.tsv` (repo paths); `rows/<addr>.cpp` = the new source for the repo path in
`head/paths.tsv`; tests unchanged (none under `tests/` unless listed); no header change (no `HEADERS/`).
Each owner now includes the header body its includers use and emits it out of line as a pick-any COMDAT through an anonymous-namespace
helper marked `Fidelity: scaffolding, not retail` (GOTCHAS nf86 / nf88 / nf135; forms of 0x008C7A70, 0x008C1600, 0x00873A10, 0x00C56E60).

## Rows and what they serve
0x00CD23B9 CScriptGameResourceObjectScriptedThingBase::IsValid. engine/CScriptGameResourceObjectScriptedThingBase.h declares it without a body,
and its includers (landed 0x00D3A4A0, held 0x00DE4710) spell `inline __declspec(noinline) bool ...::IsValid() const { return !PImp.IsNull(); }`
locally. So the owner spells the same text over the shared header (held 0x00DE4710's header set), plus the address helper: one pick-any COMDAT.
**Flag:** the body stays row-local (three copies of one line) rather than moving into the header; a header opt-in would need a ppid proof over
the includers. Listed in FLAGS.tsv. HEAD strict was HEADER_POLICY (a `_Layout` subclass): the port passes strict. Held row served: 0x00DE4710.
Note (pre-existing at HEAD, now cleared): landed 0x00D3A4A0's pick-any IsValid against this strong row was itself an LNK2005 pair.

## Grades (vland --recheck-landed; ns = plain, st = LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1)
```
address	head_ns	head_st	new_ns	new_st	test
00cd23b9	MATCH	HEADER_POLICY	MATCH	MATCH	PASS
```
## Gates on the new strict objects (evidence/GATES.tsv)
```
address	grade	test	pdb_sets	purity_src	purity_test	own_split	pairs	new_table
00cd23b9	MATCH	PASS	fablewin	genuine	genuine	-	0	0
```
## pk_all (--merge-anon --fold-eg), new object; NEQ / AMBIG lines with the HEAD verdict
```
00cd23b9 new:  2 NOADDR 
```
## Tracker simulation (respell of these rows' selves, evidence/TRACKER_SIM.tsv)
0 moves.

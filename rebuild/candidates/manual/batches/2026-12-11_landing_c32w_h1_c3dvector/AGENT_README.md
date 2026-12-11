# C32W in-place unit h1_c3dvector: C3DVector members

Ruling R-LNK2005-HEADER (coordinator, 2026-12-11: port). Form: BRIEF_FIX1 in-place unit. `orig/` = HEAD source and test;
`head/` = HEAD payload (recheck.py at the worktree), `paths.tsv` (repo paths); `rows/<addr>.cpp` = the new source for the repo path in
`head/paths.tsv`; tests unchanged (none under `tests/` unless listed); no header change (no `HEADERS/`).
Each owner now includes the header body its includers use and emits it out of line as a pick-any COMDAT through an anonymous-namespace
helper marked `Fidelity: scaffolding, not retail` (GOTCHAS nf86 / nf88 / nf135; forms of 0x008C7A70, 0x008C1600, 0x00873A10, 0x00C56E60).

## Rows and what they serve
0x00C25970 C3DVector::GetMagnitude, 0x00C25860 Cross, 0x0043CE90 Initialise(float,float,float): engine/C3DVector.h bodies (FABLE_RETAIL_C3DVECTOR
plus the held rows' opt-ins). Held rows served (LNK2005 cleared): 0x00698170, 0x006AF7D0, 0x00A18FC0, 0x00A36A80, 0x00BCEE20 (run c1), 0x0072FB70.
0x00C25970's leaf was the bare `GetMagnitude`; now `?GetMagnitude@C3DVector@@QBEMXZ` (SELF_SYMBOLS). HEAD strict for 0x00C25970 / 0x0043CE90
was HEADER_POLICY (local model): the ports pass strict.
Evidence the body is a header inline: FableWin keeps GetMagnitude in world.obj (ghidra_out/fablewin_obj_functions.tsv), not a C3DVector TU.

## Grades (vland --recheck-landed; ns = plain, st = LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1)
```
address	head_ns	head_st	new_ns	new_st	test
00c25970	MATCH	HEADER_POLICY	MATCH	MATCH	PASS
00c25860	MATCH	MATCH	MATCH	MATCH	PASS
0043ce90	MATCH	HEADER_POLICY	MATCH	MATCH	PASS
```
## Gates on the new strict objects (evidence/GATES.tsv)
```
address	grade	test	pdb_sets	purity_src	purity_test	own_split	pairs	new_table
0043ce90	MATCH	PASS	fablewin	genuine	genuine	-	0	0
00c25860	MATCH	PASS	fablewin	genuine	genuine	-	0	0
00c25970	MATCH	PASS	fablewin	genuine	genuine	-	0	0
```
## pk_all (--merge-anon --fold-eg), new object; NEQ / AMBIG lines with the HEAD verdict
```
0043ce90 new:  1 NOADDR 
00c25860 new:  3 NOADDR 
00c25970 new:  4 NOADDR 
```
## Tracker simulation (respell of these rows' selves, evidence/TRACKER_SIM.tsv)
0 moves.
SELF_SYMBOLS.tsv: the leaf respellings (the strict leaf gate needs the decorated symbol the object emits).

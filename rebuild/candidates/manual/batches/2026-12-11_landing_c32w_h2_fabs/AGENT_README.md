# C32W in-place unit h2_fabs: fabs(float)

Ruling R-LNK2005-HEADER (coordinator, 2026-12-11: port). Form: BRIEF_FIX1 in-place unit. `orig/` = HEAD source and test;
`head/` = HEAD payload (recheck.py at the worktree), `paths.tsv` (repo paths); `rows/<addr>.cpp` = the new source for the repo path in
`head/paths.tsv`; tests unchanged (none under `tests/` unless listed); no header change (no `HEADERS/`).
Each owner now includes the header body its includers use and emits it out of line as a pick-any COMDAT through an anonymous-namespace
helper marked `Fidelity: scaffolding, not retail` (GOTCHAS nf86 / nf88 / nf135; forms of 0x008C7A70, 0x008C1600, 0x00873A10, 0x00C56E60).

## Rows and what they serve
0x00415A10 `fabs(float)`: the <math.h> C++ overload, emitted through a cast address helper. Held rows served: 0x00698170, 0x00A18FC0 (run c1).

## Grades (vland --recheck-landed; ns = plain, st = LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1)
```
address	head_ns	head_st	new_ns	new_st	test
00415a10	MATCH	MATCH	MATCH	MATCH	PASS
```
## Gates on the new strict objects (evidence/GATES.tsv)
```
address	grade	test	pdb_sets	purity_src	purity_test	own_split	pairs	new_table
00415a10	MATCH	PASS	fablewin	genuine	genuine	-	0	0
```
## pk_all (--merge-anon --fold-eg), new object; NEQ / AMBIG lines with the HEAD verdict
```
00415a10 new:  2 NOADDR 
```
## Tracker simulation (respell of these rows' selves, evidence/TRACKER_SIM.tsv)
0 moves.

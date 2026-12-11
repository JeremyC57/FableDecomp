# C32W in-place unit h7_crighthandedset: CRightHandedSet GetRight and ctor

Ruling R-LNK2005-HEADER (coordinator, 2026-12-11: port). Form: BRIEF_FIX1 in-place unit. `orig/` = HEAD source and test;
`head/` = HEAD payload (recheck.py at the worktree), `paths.tsv` (repo paths); `rows/<addr>.cpp` = the new source for the repo path in
`head/paths.tsv`; tests unchanged (none under `tests/` unless listed); no header change (no `HEADERS/`).
Each owner now includes the header body its includers use and emits it out of line as a pick-any COMDAT through an anonymous-namespace
helper marked `Fidelity: scaffolding, not retail` (GOTCHAS nf86 / nf88 / nf135; forms of 0x008C7A70, 0x008C1600, 0x00873A10, 0x00C56E60).

## Rows and what they serve
0x0049CE00 CRightHandedSet::GetRight (address helper) and 0x00487050 the ctor (CRIGHTHANDEDSET_CTOR_INLINE; placement new). Leaves respelt to the
decorated symbols (SELF_SYMBOLS); HEAD strict was HEADER_POLICY for both. Held rows served: 0x00941900 (run c1), 0x0072FB70, 0x008F12D0.

## Grades (vland --recheck-landed; ns = plain, st = LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1)
```
address	head_ns	head_st	new_ns	new_st	test
0049ce00	MATCH	HEADER_POLICY	MATCH	MATCH	PASS
00487050	MATCH	HEADER_POLICY	MATCH	MATCH	PASS
```
## Gates on the new strict objects (evidence/GATES.tsv)
```
address	grade	test	pdb_sets	purity_src	purity_test	own_split	pairs	new_table
00487050	MATCH	PASS	egor,fablewin	genuine	genuine	-	0	0
0049ce00	MATCH	PASS	egor,fablewin	genuine	genuine	-	0	0
```
## pk_all (--merge-anon --fold-eg), new object; NEQ / AMBIG lines with the HEAD verdict
```
00487050 new:  1 EQ  2 NOADDR 
0049ce00 new:  3 NOADDR 
```
## Tracker simulation (respell of these rows' selves, evidence/TRACKER_SIM.tsv)
0 moves.
SELF_SYMBOLS.tsv: the leaf respellings (the strict leaf gate needs the decorated symbol the object emits).

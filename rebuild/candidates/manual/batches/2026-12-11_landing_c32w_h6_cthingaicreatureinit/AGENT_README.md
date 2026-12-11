# C32W in-place unit h6_cthingaicreatureinit: CThingAICreatureInit ctor

Ruling R-LNK2005-HEADER (coordinator, 2026-12-11: port). Form: BRIEF_FIX1 in-place unit. `orig/` = HEAD source and test;
`head/` = HEAD payload (recheck.py at the worktree), `paths.tsv` (repo paths); `rows/<addr>.cpp` = the new source for the repo path in
`head/paths.tsv`; tests unchanged (none under `tests/` unless listed); no header change (no `HEADERS/`).
Each owner now includes the header body its includers use and emits it out of line as a pick-any COMDAT through an anonymous-namespace
helper marked `Fidelity: scaffolding, not retail` (GOTCHAS nf86 / nf88 / nf135; forms of 0x008C7A70, 0x008C1600, 0x00873A10, 0x00C56E60).

## Rows and what they serve
0x004FACD0 the CThingAICreatureInit ctor (engine/CThingAICreatureInit.h, CTHINGAICREATUREINIT_CTOR_BODY; placement new at inline_depth(0)).
Leaf respelt to the decorated ctor (SELF_SYMBOLS). HEAD strict was HEADER_POLICY. Held row served: 0x0062CBB0 (held: tracker).

## Grades (vland --recheck-landed; ns = plain, st = LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1)
```
address	head_ns	head_st	new_ns	new_st	test
004facd0	RELOCATION_MATCH	HEADER_POLICY	RELOCATION_MATCH	RELOCATION_MATCH	PASS
```
## Gates on the new strict objects (evidence/GATES.tsv)
```
address	grade	test	pdb_sets	purity_src	purity_test	own_split	pairs	new_table
004facd0	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	-	1	0
```
## pk_all (--merge-anon --fold-eg), new object; NEQ / AMBIG lines with the HEAD verdict
```
004facd0 new:  1 EQ  1 NOADDR 
```
## Tracker simulation (respell of these rows' selves, evidence/TRACKER_SIM.tsv)
0 moves.
SELF_SYMBOLS.tsv: the leaf respellings (the strict leaf gate needs the decorated symbol the object emits).

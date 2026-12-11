# C32W in-place unit h3_cscriptthing: CScriptThing IsAlive and ctor

Ruling R-LNK2005-HEADER (coordinator, 2026-12-11: port). Form: BRIEF_FIX1 in-place unit. `orig/` = HEAD source and test;
`head/` = HEAD payload (recheck.py at the worktree), `paths.tsv` (repo paths); `rows/<addr>.cpp` = the new source for the repo path in
`head/paths.tsv`; tests unchanged (none under `tests/` unless listed); no header change (no `HEADERS/`).
Each owner now includes the header body its includers use and emits it out of line as a pick-any COMDAT through an anonymous-namespace
helper marked `Fidelity: scaffolding, not retail` (GOTCHAS nf86 / nf88 / nf135; forms of 0x008C7A70, 0x008C1600, 0x00873A10, 0x00C56E60).

## Rows and what they serve
0x004AB130 CScriptThing::IsAlive (virtual: qualified call at inline_depth(0); `&C::f` would name a `??_9` vcall thunk) and 0x006E7B40 the
CScriptThing ctor (placement new at inline_depth(0), 0x00873A10 form). Held rows served: 0x00E200B0, 0x00EEA240, 0x00E2EC30, 0x00CFBDF0,
0x00D27D20 (still held by vtgate2, see HELD.tsv). Pre-existing debt, unchanged: pk NEQ `??_GCScriptThing@@UAEPAXI@Z` at 0x004AB170 (HEAD NEQ
too); vtgate2 BAD on 0x006E7B40 at HEAD and new (15 slots of vftable 0x01238C8C whose landed owners have stand-in selves). The new
`??2@YAPAXIPAX@Z` placement new is EQ at 0x00405C10 (stand-in self there: no clash; link with 0x00405C10 / 0x004AB170: 0 duplicates).

## Grades (vland --recheck-landed; ns = plain, st = LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1)
```
address	head_ns	head_st	new_ns	new_st	test
004ab130	MATCH	MATCH	MATCH	MATCH	PASS
006e7b40	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	PASS
```
## Gates on the new strict objects (evidence/GATES.tsv)
```
address	grade	test	pdb_sets	purity_src	purity_test	own_split	pairs	new_table
004ab130	MATCH	PASS	egor,fablewin	genuine	genuine	-	0	0
006e7b40	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	-	2	0
```
## pk_all (--merge-anon --fold-eg), new object; NEQ / AMBIG lines with the HEAD verdict
```
004ab130 new:  3 NOADDR 
006e7b40 new:  1 EQ  1 NEQ  3 NOADDR 
   NEQ 004ab170 ??_GCScriptThing@@UAEPAXI@Z (head: NEQ)
```
## Tracker simulation (respell of these rows' selves, evidence/TRACKER_SIM.tsv)
0 moves.

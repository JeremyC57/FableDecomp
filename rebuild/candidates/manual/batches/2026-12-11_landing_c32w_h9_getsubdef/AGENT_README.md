# C32W in-place unit h9_getsubdef: GetSubDef instances

Ruling R-LNK2005-HEADER (coordinator, 2026-12-11: port). Form: BRIEF_FIX1 in-place unit. `orig/` = HEAD source and test;
`head/` = HEAD payload (recheck.py at the worktree), `paths.tsv` (repo paths); `rows/<addr>.cpp` = the new source for the repo path in
`head/paths.tsv`; tests unchanged (none under `tests/` unless listed); no header change (no `HEADERS/`).
Each owner now includes the header body its includers use and emits it out of line as a pick-any COMDAT through an anonymous-namespace
helper marked `Fidelity: scaffolding, not retail` (GOTCHAS nf86 / nf88 / nf135; forms of 0x008C7A70, 0x008C1600, 0x00873A10, 0x00C56E60).

## Rows and what they serve
GetSubDef<T> instances on CDefClassBase_GetSubDef.h, the 0x008C7A70 form exactly: 0x00669580 <CSpecialEffectsDef>, 0x007D4BD0
<CTavernGameCoinGolfDef>, 0x008F27A0 <CTavernGameCardBaseDef>, 0x00485815 <CCreatureDef> (the row-head size pragmas dropped: the header block
supplies them). Held rows served: 0x00871A80, 0x007D2FF0, 0x008F12D0, 0x0072FB70. own_split on 0x00669580 (a QAE / AAV spelling of another
row) is pre-existing at HEAD.

## Grades (vland --recheck-landed; ns = plain, st = LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1)
```
address	head_ns	head_st	new_ns	new_st	test
00485815	RELOCATION_MATCH	HEADER_POLICY	RELOCATION_MATCH	RELOCATION_MATCH	PASS
00669580	RELOCATION_MATCH	HEADER_POLICY	RELOCATION_MATCH	RELOCATION_MATCH	PASS
007d4bd0	RELOCATION_MATCH	HEADER_POLICY	RELOCATION_MATCH	RELOCATION_MATCH	PASS
008f27a0	RELOCATION_MATCH	HEADER_POLICY	RELOCATION_MATCH	RELOCATION_MATCH	PASS
```
## Gates on the new strict objects (evidence/GATES.tsv)
```
address	grade	test	pdb_sets	purity_src	purity_test	own_split	pairs	new_table
00485815	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	-	3	0
00669580	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	??$GetSubDef@VCSpecialEffectsDef@@@CDefClassBase@@QAE_NAAV?$CDefPointer@VCSpecialEffectsDef@@@@@Z;?GetSubDef@CDefClassBase@@QAE_NPAV?$CDefP
007d4bd0	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	-	3	0
008f27a0	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	-	3	0
```
## pk_all (--merge-anon --fold-eg), new object; NEQ / AMBIG lines with the HEAD verdict
```
00485815 new:  13 NOADDR 
00669580 new:  13 NOADDR 
007d4bd0 new:  1 EQ  12 NOADDR 
008f27a0 new:  13 NOADDR 
```
## Tracker simulation (respell of these rows' selves, evidence/TRACKER_SIM.tsv)
0 moves.

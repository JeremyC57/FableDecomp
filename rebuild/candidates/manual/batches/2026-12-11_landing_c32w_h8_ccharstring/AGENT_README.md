# C32W in-place unit h8_ccharstring: CCharString members

Ruling R-LNK2005-HEADER (coordinator, 2026-12-11: port). Form: BRIEF_FIX1 in-place unit. `orig/` = HEAD source and test;
`head/` = HEAD payload (recheck.py at the worktree), `paths.tsv` (repo paths); `rows/<addr>.cpp` = the new source for the repo path in
`head/paths.tsv`; tests unchanged (none under `tests/` unless listed); no header change (no `HEADERS/`).
Each owner now includes the header body its includers use and emits it out of line as a pick-any COMDAT through an anonymous-namespace
helper marked `Fidelity: scaffolding, not retail` (GOTCHAS nf86 / nf88 / nf135; forms of 0x008C7A70, 0x008C1600, 0x00873A10, 0x00C56E60).

## Rows and what they serve
0x00404310 CCharString::GetCRC (GETCRC_INLINE), 0x0099F100 `CCharString::operator+=(const char*)`, 0x0099F180 `operator+=(char)`, 0x009A0430
`~CCharStringData` (qualified dtor at inline_depth(0)). Held rows served: 0x0099F600, 0x0099F7A0, 0x00A36A80 (run c1).
**TU-mate caveat (ruling asked, RULINGS_NEEDED.tsv R-TUMATE):** 0x0099F100 / 0x0099F180 / 0x009A0430 lie in the lib_char_string block and FableWin
keeps their copies in lib_char_string.obj, the TU of the held operator+ rows; Codex's header comment says "the char-string translation unit
defines both append overloads". They may be non-inline TU-mates rather than header inlines. The held rows need the body visible to match
(declaration-only 0x0099F600: DIFFER), so the port follows R-LNK2005-HEADER and each source says "Inferred:". GetCRC (FableWin main.obj) is a
header inline.
0x009A0430 got a comment-only edit (its Inferred: line) after the unit grade; regraded alone with q.py: RELOCATION_MATCH.

## Grades (vland --recheck-landed; ns = plain, st = LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1)
```
address	head_ns	head_st	new_ns	new_st	test
00404310	RELOCATION_MATCH	HEADER_POLICY	RELOCATION_MATCH	RELOCATION_MATCH	PASS
0099f100	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	PASS
0099f180	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	PASS
009a0430	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	PASS
```
## Gates on the new strict objects (evidence/GATES.tsv)
```
address	grade	test	pdb_sets	purity_src	purity_test	own_split	pairs	new_table
00404310	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	-	2	0
0099f100	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	-	4	0
0099f180	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	-	4	0
009a0430	RELOCATION_MATCH	PASS	fablewin	genuine	genuine	-	1	0
```
## pk_all (--merge-anon --fold-eg), new object; NEQ / AMBIG lines with the HEAD verdict
```
00404310 new:  2 EQ  3 NOADDR 
0099f100 new:  4 EQ  11 NOADDR 
0099f180 new:  4 EQ  11 NOADDR 
009a0430 new:  3 NOADDR 
```
## Tracker simulation (respell of these rows' selves, evidence/TRACKER_SIM.tsv)
0 moves.

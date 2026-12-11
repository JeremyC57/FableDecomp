# C32W in-place unit h10_ctexture: CTexture getters

Ruling R-LNK2005-HEADER (coordinator, 2026-12-11: port). Form: BRIEF_FIX1 in-place unit. `orig/` = HEAD source and test;
`head/` = HEAD payload (recheck.py at the worktree), `paths.tsv` (repo paths); `rows/<addr>.cpp` = the new source for the repo path in
`head/paths.tsv`; tests unchanged (none under `tests/` unless listed); no header change (no `HEADERS/`).
Each owner now includes the header body its includers use and emits it out of line as a pick-any COMDAT through an anonymous-namespace
helper marked `Fidelity: scaffolding, not retail` (GOTCHAS nf86 / nf88 / nf135; forms of 0x008C7A70, 0x008C1600, 0x00873A10, 0x00C56E60).

## Rows and what they serve
CTexture getters on engine/CTexture.h with the held rows' header sets: 0x009F9D80 GetPixelFormat, 0x009F9DB0 GetDimensions, 0x009F9DE0 Unlock,
0x009F9DF0 GetNoLevels, 0x009F9E80 GetLevelByteLength, 0x009FA450 Lock (prelude of held 0x009FB110), 0x004372A0 GetWidth, 0x004372C0 GetHeight
(prelude of held 0x00A68690). Held rows served: 0x009FB110, 0x00A68690.
0x004372A0 / 0x004372C0: leaves respelt from `GetWidth@CTexture` / `GetHeight@CTexture` to the decorated FableWin.pdb symbols (one PDB set;
SELF_SYMBOLS), and relabel.tsv moves their manifest names off the wrong stand-ins (`CSubtitleRenderer::GetTextWidthFromText`,
`vector<bool>::operator[]`); the STANDIN_LEAF warning names that catalog label, which relabel.tsv fixes. HEAD strict was HEADER_POLICY on five rows.
**TU-mate caveat (R-TUMATE):** the six 0x009F9xxx getters lie in the lib_texture block and FableWin keeps them in lib_texture.obj; possibly
non-inline TU-mates of 0x009FB110 (sources say "Inferred:"). GetWidth (FableWin player_gui.obj) is a header inline.
Pre-existing warnings, unchanged: 0x009FA450 RELOC_NAME (WaitWhileResourceIsBusy at 0x00A0AA70 has a stand-in label).

## Grades (vland --recheck-landed; ns = plain, st = LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1)
```
address	head_ns	head_st	new_ns	new_st	test
004372a0	RELOCATION_MATCH	HEADER_POLICY	RELOCATION_MATCH	RELOCATION_MATCH	PASS
004372c0	RELOCATION_MATCH	HEADER_POLICY	RELOCATION_MATCH	RELOCATION_MATCH	PASS
009f9d80	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	PASS
009f9db0	MATCH	MATCH	MATCH	MATCH	PASS
009f9de0	MATCH	MATCH	MATCH	MATCH	PASS
009f9df0	MATCH	HEADER_POLICY	MATCH	MATCH	PASS
009f9e80	RELOCATION_MATCH	HEADER_POLICY	RELOCATION_MATCH	RELOCATION_MATCH	PASS
009fa450	RELOCATION_MATCH	HEADER_POLICY	RELOCATION_MATCH	RELOCATION_MATCH	PASS
```
## Gates on the new strict objects (evidence/GATES.tsv)
```
address	grade	test	pdb_sets	purity_src	purity_test	own_split	pairs	new_table
004372a0	RELOCATION_MATCH	PASS	fablewin	genuine	genuine	-	1	0
004372c0	RELOCATION_MATCH	PASS	fablewin	genuine	genuine	-	1	0
009f9d80	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	-	1	0
009f9db0	MATCH	PASS	egor,fablewin	genuine	genuine	-	0	0
009f9de0	MATCH	PASS	egor,fablewin	genuine	genuine	-	0	0
009f9df0	MATCH	PASS	egor,fablewin	genuine	genuine	-	0	0
009f9e80	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	-	2	0
009fa450	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	-	2	0
```
## pk_all (--merge-anon --fold-eg), new object; NEQ / AMBIG lines with the HEAD verdict
```
004372a0 new:  1 NOADDR 
004372c0 new:  1 NOADDR 
009f9d80 new:  2 NOADDR 
009f9db0 new:  2 NOADDR 
009f9de0 new:  1 NOADDR 
009f9df0 new:  1 NOADDR 
009f9e80 new:  1 EQ  2 NOADDR 
009fa450 new:  1 EQ  9 NOADDR 
```
## Tracker simulation (respell of these rows' selves, evidence/TRACKER_SIM.tsv)
0 moves.
SELF_SYMBOLS.tsv: the leaf respellings (the strict leaf gate needs the decorated symbol the object emits).
relabel.tsv: manifest module / name lines to respell to the leaf's demangled name.

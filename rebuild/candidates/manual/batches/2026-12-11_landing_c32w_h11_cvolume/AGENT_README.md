# C32W in-place unit h11_cvolume: CVolume / CVolumeTexture members

Ruling R-LNK2005-HEADER (coordinator, 2026-12-11: port). Form: BRIEF_FIX1 in-place unit. `orig/` = HEAD source and test;
`head/` = HEAD payload (recheck.py at the worktree), `paths.tsv` (repo paths); `rows/<addr>.cpp` = the new source for the repo path in
`head/paths.tsv`; tests unchanged (none under `tests/` unless listed); no header change (no `HEADERS/`).
Each owner now includes the header body its includers use and emits it out of line as a pick-any COMDAT through an anonymous-namespace
helper marked `Fidelity: scaffolding, not retail` (GOTCHAS nf86 / nf88 / nf135; forms of 0x008C7A70, 0x008C1600, 0x00873A10, 0x00C56E60).

## Rows and what they serve
0x009FCCF0 `CVolume::~CVolume` (qualified dtor at inline_depth(0)), 0x00A68370 CVolumeTexture::Initialise (address helper; its header body
inlines the protected CreateTexture, so the object emits CreateTexture pick-any too) and 0x00A685E0 CVolumeTexture::Lock. Preludes of held
0x00A68690 / 0x00A68DE0. Held rows served: 0x00A68690, 0x00A68DE0. Pre-existing warnings, unchanged: RELOC_ALIAS (D3DX import thunk) and
RELOC_NAME (0x00A0AA70 stand-in label).

## Grades (vland --recheck-landed; ns = plain, st = LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1)
```
address	head_ns	head_st	new_ns	new_st	test
009fccf0	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	PASS
00a68370	RELOCATION_MATCH	HEADER_POLICY	RELOCATION_MATCH	RELOCATION_MATCH	PASS
00a685e0	RELOCATION_MATCH	HEADER_POLICY	RELOCATION_MATCH	RELOCATION_MATCH	PASS
```
## Gates on the new strict objects (evidence/GATES.tsv)
```
address	grade	test	pdb_sets	purity_src	purity_test	own_split	pairs	new_table
009fccf0	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	-	3	0
00a68370	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	-	8	0
00a685e0	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	-	2	0
```
## pk_all (--merge-anon --fold-eg), new object; NEQ / AMBIG lines with the HEAD verdict
```
009fccf0 new:  1 EQ  1 NOADDR 
00a68370 new:  12 NOADDR 
00a685e0 new:  13 NOADDR 
```
## Tracker simulation (respell of these rows' selves, evidence/TRACKER_SIM.tsv)
0 moves.

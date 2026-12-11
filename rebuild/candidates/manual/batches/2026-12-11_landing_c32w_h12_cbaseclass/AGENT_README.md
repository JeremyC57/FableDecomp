# C32W in-place unit h12_cbaseclass: CBaseClass / CInitBaseClass (incl. BAKED 0x0099A410)

Ruling R-LNK2005-HEADER (coordinator, 2026-12-11: port). Form: BRIEF_FIX1 in-place unit. `orig/` = HEAD source and test;
`head/` = HEAD payload (recheck.py at the worktree), `paths.tsv` (repo paths); `rows/<addr>.cpp` = the new source for the repo path in
`head/paths.tsv`; tests unchanged except `tests/0099a410_test.cpp` (Codex pass 32); no header change (no `HEADERS/`).
Each owner now includes the header body its includers use and emits it out of line as a pick-any COMDAT through an anonymous-namespace
helper marked `Fidelity: scaffolding, not retail` (GOTCHAS nf86 / nf88 / nf135; forms of 0x008C7A70, 0x008C1600, 0x00873A10, 0x00C56E60).

## Rows and what they serve
0x0099A2E0 `CBaseClass::~CBaseClass` (header FABLE_RETAIL_CBASECLASS_INLINE_DESTRUCTOR_PASS32; qualified dtor at inline_depth(0)), 0x0099A360
`CInitBaseClass::Uninitialise` (header FABLE_RETAIL_CINITBASECLASS_INLINE_UNINITIALISE_PASS32; protected, so the nf88 never-instantiated
anonymous derived class, 0x008C1600 form), and **0x0099A410 `~CInitBaseClass` in place: the landed BAKED row is replaced by Codex pass 32's
genuine source and test** (copied unchanged from the return: `rows/0099a410.cpp`, `tests/0099a410_test.cpp`; no `__asm` / `_emit` / `naked` /
`/alternatename`). Leaf `?dtor_CInitBaseClass@CInitBaseClass@@QAEXXZ` -> `??1CInitBaseClass@@UAE@XZ` (Ego_r + FableWin; SELF_SYMBOLS), relabel
`_global::~CInitBaseClass` -> `CInitBaseClass::~CInitBaseClass`. CATALOG_CHANGES.tsv: the PassPattern `PASS_INITBASE_DTOR` -> `0099a410_TEST PASS`
(the new test's line). The test is a model test (defines its own copy of the dtor unless FABLE_TEST_LINK_SUBJECT): ruling R-HOSTMODEL.
Counter 0x013BCA14: both rows now spell it `?GNoInitClassesInitialised@@3KA` (Ego_d.pdb public: one PDB set; the header's name). TABLE_CHANGES
replaces the stand-ins `?g_count@@3HA` (0x0099A360) and `?g_initCount@@3HA` (0x0099A410). Tracker: 0x013BCA14 split_unknown -> split_fixable
(already a split: no new split); 0x0099A410 stays split_fixable. Both are left only by other landed rows' stand-in spellings, listed in
$A/NAME_FIXES.tsv (0x0099A490 counter; 0x004E59E1 / 0x00419352 / 0x004E0A1F callers of the dtor). pk: `??_GCBaseClass` EQ_AMBIG at
0x004371F0 / 0x0099A470 (same as the 0x0099A2E0 HEAD object); 0 NEQ. Link (full definers, ported owners): 0x0099A410 5 definers, 0 duplicates.

## Grades (vland --recheck-landed; ns = plain, st = LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1)
```
address	head_ns	head_st	new_ns	new_st	test
0099a2e0	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	PASS
0099a360	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	RELOCATION_MATCH	PASS
0099a410	RELOCATION_MATCH	HEADER_POLICY	RELOCATION_MATCH	RELOCATION_MATCH	PASS
```
## Gates on the new strict objects (evidence/GATES.tsv)
```
address	grade	test	pdb_sets	purity_src	purity_test	own_split	pairs	new_table
0099a2e0	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	??1CBase@@UAE@XZ;??1CBase@NParticleEngine@@QAE@XZ;??1CBase_0099a2e0@@QAE@XZ	1	0
0099a360	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	-	1	1
0099a410	RELOCATION_MATCH	PASS	egor,fablewin	genuine	genuine	??1CInitBaseClass@@QAE@XZ;?Release_0099a410@Part@@QAEXXZ;?outer@FableDestVal_004e0a1f_t@@QAIXXZ	3	1
```
## pk_all (--merge-anon --fold-eg), new object; NEQ / AMBIG lines with the HEAD verdict
```
0099a2e0 new:  2 EQ_AMBIG  1 NOADDR 
   EQ_AMBIG 004371f0 ??_GCBaseClass@@UAEPAXI@Z (head: EQ_AMBIG)
   EQ_AMBIG 0099a470 ??_GCBaseClass@@UAEPAXI@Z (head: EQ_AMBIG)
0099a360 new:  1 NOADDR 
0099a410 new:  3 EQ  2 EQ_AMBIG 
   EQ_AMBIG 004371f0 ??_GCBaseClass@@UAEPAXI@Z (head: absent)
   EQ_AMBIG 0099a470 ??_GCBaseClass@@UAEPAXI@Z (head: absent)
```
## Tracker simulation (respell of these rows' selves, evidence/TRACKER_SIM.tsv)
2 moves.
```
address	old	new	spellings_new
0099a410	split_fixable	split_fixable	??1CInitBaseClass@@QAE@XZ (004e59e1) || ??1CInitBaseClass@@UAE@XZ (009a5800,self) || ?Release_0099a410@Part@@QAEXXZ (00419352) || ?outer@FableDestVal_004e0a1f_t@@QAIXXZ (004e0a1f)
013bca14	split_unknown	split_fixable	?GNoInitClassesInitialised@@3KA (0099a360) || ?g_count@@3HA (0099a360) || ?g_initCount@@3HA (0099a410) || ?g_initialisedCount_013bca14@@3JA (0099a490)
```
SELF_SYMBOLS.tsv: the leaf respellings (the strict leaf gate needs the decorated symbol the object emits).
relabel.tsv: manifest module / name lines to respell to the leaf's demangled name.

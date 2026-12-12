# C32X run s1d: 0x00A12D20 CPhysicsMeshObject::GetNavigationLineList (land AFTER s1e)

Coordinator ruling 2026-12-12: s1e (the 0x00BDB750 self respell) lands first, then this run. With s1e landed, the post pk replay
passes this row (evidence/POSTPK_S1E_S1D.txt: OK, 3 EQ). The NAME_FIXES line is gone: s1e does the respell. The original
finding follows.

The row grades RELOCATION_MATCH (strict and plain) and its test passes (C32X port, links the row object), but the stage_pk replay
fails it:

`gained copy, not EQ, reachable (R524-1): EQ_AMBIG ... ??$__uninitialized_copy@PAVC2DLineF@@PAV1@@std@@YIPAVC2DLineF@@PAV1@00ABU__false_type@0@@Z`

The object's pick-any copy (56 B) is EQ to 0x00A13490, which reloc_bindings binds to that name (witness 0x00A13800). But HEAD also
gives the same name to the landed row 0x00BDB750 (self_symbols, 62 B, callers 0x00BDB9B0 / 0x00BDB9F0), so pk_all reads the
copy as EQ_AMBIG: EQ at 00a13490, NEQ at 00bdb750. R-WFB1-AMBIG only reads EQ_AMBIG as EQ when the lengths are equal (56 vs 62 here).
Two retail bodies cannot share one pick-any COMDAT name, so one of the two addresses has the wrong name ("one address, one name").
It is 0x00BDB750. The landed caller 0x00BDB9F0 `vector<CVertexShaderConstant>::operator=` calls it, and reloc_bindings already binds
`??$__uninitialized_copy@PBVCVertexShaderConstant@@PAV1@@std@@YIPAVCVertexShaderConstant@@PBV1@0PAV1@ABU__false_type@0@@Z` to it
(witness 00bdb9f0). The tracker already reads 00bdb750 as `split_unknown` over exactly these two spellings. s1e respells it.
s1e re-authors 0x00BDB750 on engine/CVertexShaderConstant.h as an in-place run (bytes SAME). No gate lowered.

| Row | Leaf | Test |
|---|---|---|
| 0x00A12D20 | `?GetNavigationLineList@CPhysicsMeshObject@@QBEXAAV?$vector@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@J@Z` | C32X port of the Codex test: the GetNavigationLines(long) callee is a fixture with the landed body; 336 cases |

## Landing order
After s1e. TABLE_CHANGES: 1 add (GetNavigationLines -> 0x00A73D70, witness 00a12d20), tabsim 0 misses.

## Gates (evidence/GATES.txt)
- 00a12d20	strict RELOCATION_MATCH PASS	nonstrict RELOCATION_MATCH PASS	purity genuine/genuine	banned -	pdb egor,fablewin	pk [2 EQ  2 EQ_AMBIG  23 NOADDR  1leaf]	link [definers=4 no_object=0 own_dups=0]	vt []	self unchanged	warns -	test links-row
- tracker: 0 moves, 0 new splits; link: 0 duplicates, every definer compiled

## Tracker (evidence/TRACKER_SIM.tsv)
No status move (00a12d20 is already `agree_unverified` under this spelling). EXPECTED_MOVES has its header only.

## T3_PORT_QUEUE lines settled
None (case-insensitive grep: no line).

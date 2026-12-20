# B_SCENEGRIDVEC_1: the vector<CCountedPointer<CEngineSceneGrid> > helper family leaves the CUnprovenPointee_00b97cb0 stand-in and row-local models for the shared CCountedPointer / STLport headers, so each helper is bound by one spelling

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Carried under A's batch-3 ruling (3) (0x00B95F60, CEngineSceneGrid
family; address in B2's INFLIGHT before staging). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_SCENEGRIDVEC_1.tsv`,
`logs/HAND.tsv`, `logs/edits.patch`). Built at __BASE__. Gated at __GATED__.
**REVIEW** (self respells of stand-in / row-local models; one copy row gains existing opt-ins; no header edit, no flag change).

**Problem.** vector<CCountedPointer<CEngineSceneGrid> >::_M_insert_overflow 0x00B97CB0 and _M_fill_insert 0x00B97E90 were spelt over a stand-in
pointee `CUnprovenPointee_00b97cb0`, so their callees were bound twice: 0x00B95F60 __uninitialized_copy, 0x00B95FA0 __uninitialized_fill_n,
0x00B96920 __destroy_aux, 0x00B96760 fill, 0x00B96150 uninitialized_fill_n and 0x00B96280 __copy_backward by the stand-in spelling (from the two
vector rows) and by the CEngineSceneGrid spelling (from CEngineSceneMap::ResizeLevels 0x00B94540, vector ctor 0x00B97AF0, resize 0x00B98170), and
0x00B97E90 itself was bound as IAEX..CEngineSceneGrid by resize while defining QAEX..CUnprovenPointee. 0x00B95FA0 / 0x00B96920 / 0x00B967C0 / 0x00B95F60
were generated Dinkumware-shaped stand-ins (`UninitFillN_CCountedPointer_00b95fa0`, `DestroyRange_CountedPointer_00b96920`, `Move_CountedPointer_00b967c0`,
a mislabelled `_Uninit_copy<pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > >`) over row-local CCountedPointer models.
Pointee evidence: FableWin.pdb names vector<CCountedPointer<CEngineSceneGrid> > members (101 CCountedPointer@VCEngineSceneGrid spellings), and the
landed callers above bind these exact instances under CEngineSceneGrid.

**Rows (8, all in band).** Seven selves are explicit instantiations on engine/CCountedPointer.h (FABLE_RETAIL_CCOUNTEDPOINTER + _RELEASEDATA, so
ReleaseData 0x00B953E0 stays out of line as retail calls it) + stlport/fable_containers.h (FABLE_RETAIL_STLP_VECTOR), __fastcall through the
headers' existing opt-ins (FABLE_RETAIL_GROUP_REMAP_PASS29, _STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26, _STLP_DESTROY_AUX_FASTCALL, _STLP_FILL_FASTCALL),
catalog flags, pk_all NEQ 0 each:
- 0x00B97CB0 `?_M_insert_overflow@?$vector@V?$CCountedPointer@VCEngineSceneGrid@@@@...IAEX...` RELOCATION_MATCH (LEAFEQ through three HAND callee pairs).
- 0x00B97E90 `?_M_fill_insert@?$vector@V?$CCountedPointer@VCEngineSceneGrid@@@@...IAEX...` RELOCATION_MATCH (adds _STLP_VECTOR_OVERFLOW_DECL_ONLY,
  _RANDOM_ACCESS_COPY_BACKWARD, _COPY_BACKWARD_NOINLINE, _FILL_NOINLINE, _UNINITIALIZED_FILL_N_NOINLINE, FABLE_STLP_OUTOFLINE_UNINIT_COPY; GROUP_REMAP_PASS29
  gives the Ego_r/FableWin protected access resize binds). LEAFEQ through five HAND callee pairs.
- 0x00B95FA0 __uninitialized_fill_n MATCH; 0x00B95F60 __uninitialized_copy MATCH; 0x00B96760 fill RELOCATION_MATCH; 0x00B96920 __destroy_aux
  RELOCATION_MATCH; 0x00B967C0 __copy RELOCATION_MATCH.
- 0x00B94540 CEngineSceneMap::ResizeLevels (copy row, spelling unchanged): gains rebuild_abi.h + the existing FABLE_STLP_OUTOFLINE_UNINIT_FILL_N and
  FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26, so its pick-any _M_insert_overflow copy calls the out-of-line helpers as retail 0x00B97CB0 does
  (at HEAD it expanded them: 318 v 218 bytes, comdat_cmp DIFFERENT from the new self). Still RELOCATION_MATCH, pk_all NEQ unchanged (only
  ~CEngineSceneGrid 0x00B93E40, as at HEAD), LEAFEQ (HAND `sp sp -`). GROUP_REMAP_PASS29 was not used there: it would flip
  vector<CEngineSceneGridCell*>::_M_fill_insert to IAEX, away from its QAEX self 0x00B97250.
- comdat_cmp: the new 0x00B94540 vs 0x00B97CB0 19 shared / 0 differ, vs 0x00B97E90 7/0, vs 0x00B95FA0 / 0x00B96920 / 0x00B95F60 4/0 each; 0x00B97E90 vs
  0x00B96150 4/0, 0x00B98170 2/0, 0x00B96760 4/0, 0x00B97CB0 8/0; 0x00B97CB0 / 0x00B96920 vs 0x00B97AF0 5/0, 4/0. The one DIFFERENT pair is
  ReleaseData 0x00B953E0 against HEAD 0x00B96280 (unchanged row): 0x00B96280's copy is its existing NEQ debt (local default CCountedPointer.h),
  while the new copies are EQ to retail and to the landed 0x00B953E0 self.

**Names.** grep -F of the full spellings in egor / fablewin / egod_carved: fill 0x00B96760 is in fablewin_pdb_names (proven, no descriptive line);
the other six self spellings and the two unedited selves 0x00B96150 / 0x00B96280 (whose spellings become the only ones bound) are in no set:
DESCRIPTIVE.tsv adds eight `one-source:caller-binding` lines. ORACLE_EDITS.tsv respells six stand-in catalog names (0x00B97E90, 0x00B95FA0, 0x00B96760,
0x00B96920, 0x00B967C0, 0x00B95F60). TABLE_CHANGES deletes the seven CUnprovenPointee_00b97cb0 spellings (their only binders were kit rows).

**Link items cleared (group 2 wrong binding).** 0x00B95F60, 0x00B95FA0, 0x00B96150, 0x00B96280, 0x00B96760, 0x00B967C0, 0x00B96920, 0x00B97CB0, 0x00B97E90.

**Home changes.** None (each self stays the pick-any home of its instance; no copy retired, no strong home added).

**Rows touched that are in band, not on B_LIST / out of band.** 0x00B94540 (copy row, in band). Nothing out of band. No row in a pause file.
Behaviour tests of 0x00B97CB0 / 0x00B96920 are self-contained copies of the old shapes and are left unchanged.

**Moves.** EXPECTED_MOVES.tsv (9): eight -> agree_descriptive (the build predicts agree_std; the DESCRIPTIVE lines make them agree_descriptive),
0x00B96760 standin -> agree_pdb (the build's tracker check predicts catalog_standin until the ORACLE_EDITS name lands).

**Left.** 0 lines.

## Landing
- Queue subject: `land: the vector<CCountedPointer<CEngineSceneGrid> > helpers 0x00B97CB0 / 0x00B97E90 and five STLport callees leave the CUnprovenPointee stand-in for the shared CCountedPointer and STLport headers, so each is bound by one spelling, 8 rows, 9 tracker moves`
- Body: `Link-first group 2 (account B, B2; 0x00B95F60 carried under A's batch-3 ruling (3)): _M_insert_overflow 0x00B97CB0 and _M_fill_insert 0x00B97E90 were spelt over a CUnprovenPointee_00b97cb0 stand-in and four helpers were row-local Dinkumware stand-ins, so the family was bound twice. All seven are now explicit instantiations on CCountedPointer.h + fable_containers.h with existing opt-ins (no flag or header change), pk_all NEQ 0; CEngineSceneMap::ResizeLevels 0x00B94540 takes two existing out-of-line helper opt-ins so its _M_insert_overflow copy is identical to the self. Eight descriptive one-source:caller-binding names, six catalog stand-in names respelt. Built at __BASE__.`

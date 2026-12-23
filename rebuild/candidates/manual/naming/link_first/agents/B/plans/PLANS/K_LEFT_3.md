# K_LEFT_3 leftover names of the original lists: READY, 2 rows; graded and tested 2026-12-23 (SR29)

Two homes that were held only because landed rows hold differing copies of the new name; with the rule of 2026-12-23 (same source text, other flags) they can go. No header edit.

- **00b97cb0** = `std::vector<CCountedPointer<CEngineSceneGrid> >::_M_insert_overflow` (was over an invented element). It binds 00b96920, 00b95f60 and 00b95fa0 by their STLport names. DIFFCOPY_OK: row 00b94540 (CEngineSceneMap::ResizeLevels) emits a 318-byte copy: same source text (stlport/fable_containers.h), the row needs /d2inlT150 and there the two range helpers are expanded too. B6's note is right that the bytes differ; it cannot be cured in 00b94540 (with the helpers out of line the copy is EQUAL, but the row itself becomes 648 v 664 bytes), so the copy stays and its home has to link first.
- **00722130** = `std::__destroy_aux<CTCAppearanceMorphBase::CMeshMorphSet::CMeshMorphSetParts*>`, an instance of the shared template (was a function over an invented record); 00728d10 binds this name already. Strong becomes pick-any. DIFFCOPY_OK: rows 00722270 007222b0 00728d10 hold a 36-byte copy as at HEAD: same source text, the element's `~vector<CEngineTextureMorph>` called (0x005BC0D3) where the home has it expanded. The define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE (SR28) makes the row's own unused copy of `~vector<CEngineTextureMorph>` EQUAL to 005bc0d3.

All four copies are "same" in ORIG_OPEN/HARMLESS.tsv (SR28, full controls: 00722130 5 of 5 mistakes found; 00b94540 55 of 56, the missed one is the address of an empty tag). Lines for the gate: ORIG_OPEN/K_LEFT_3_DIFFCOPY_REF.tsv; proof for DIFFCOPY_OK.txt: HARMLESS.tsv.
Closes by OPEN.tsv: 00722130 00b96920 (2). 00b95fa0 keeps its second name, the one of its own row (SR30).
To claim: 00b97cb0 (released by B on 2026-12-23, C's range, C has finished there); 00722130 has B's line.

Rows (2):

- 00b97cb0 `<plans>/src4/00b97cb0.cpp`: RELOCATION_MATCH; test PASS; new self ?_M_insert_overflow@?$vector@V?$CCountedPointer@VCEngineSceneGrid@@@@V?$allocator@V?$CCountedPointer@VCEngineSceneGrid@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VCEngineSceneGrid@@@@ABV3@ABU__false_type@2@I_N@Z
- 00722130 `<plans>/src4/K_LEFT_3/00722130.cpp`: RELOCATION_MATCH; test PASS; new self ??$__destroy_aux@PAVCMeshMorphSetParts@CMeshMorphSet@CTCAppearanceMorphBase@@@std@@YIXPAVCMeshMorphSetParts@CMeshMorphSet@CTCAppearanceMorphBase@@0ABU__false_type@0@@Z

Names that become equal to the original (2): 00722130 00b96920.

Lines table: `<plans>/K_LEFT_3_lines.tsv` (2 self, 2 source, 2 test, 3 call, 3 move, 2 stays_open). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.

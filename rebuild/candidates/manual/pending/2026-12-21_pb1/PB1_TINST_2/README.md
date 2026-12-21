# PB1_TINST_2: 10 template-instance rows take the STLport spellings their callers bind, their bodies compiled from the shared STLport header

PB1 link-first hand kit (PDB-named rows, groups 1-2). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/PB1_TINST_2.tsv`, `logs/edits.patch`). Built at b1124e0a6a. Gated at b1124e0a6a: `KIT_PB1_TINST_2_GATES_PASS` (`logs/land_check.log`).

**Rows (10).** 0x00440A70 `?_M_clear@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@IAEXXZ` (was `?Destroy@Vec@@QAEXXZ`), 0x0045036F `??0?$_STLP_alloc_proxy@PA_N_NV?$allocator@_N@std@@@std@@QAE@ABV?$allocator@_N@1@PA_N@Z` (was `?Init@T@@QAEPAU1@HH@Z`), 0x00478743 `??1?$_Vector_base@VCAbilityTrackLevelDef@@V?$allocator@VCAbilityTrackLevelDef@@@std@@@std@@QAE@XZ` (was `?OnReadFinished@@YIXPAUS@@@Z`), 0x0048CA00 `??1?$_List_base@U?$pair@VC2DVector@@J@std@@V?$allocator@U?$pair@VC2DVector@@J@std@@@2@@std@@QAE@XZ` (was `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z`), 0x0056CAD0 `?clear@?$_List_base@U?$pair@VC3DVector@@M@std@@V?$allocator@U?$pair@VC3DVector@@M@std@@@2@@std@@QAEXXZ` (was `?Clear@List@@QAEXXZ`), 0x005B1DD9 `?_M_lower_bound@?$_Rb_tree@JU?$pair@$$CBJJ@std@@U?$_Select1st@U?$pair@$$CBJJ@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBJJ@std@@@2@ABJ@Z` (was `?BinarySearchTree_FindByIntKey@@YIPAUNode@@PAUTree@@PAXPAH@Z`), 0x0081C080 `?erase@?$vector@VCEntry@CSkeletalMorphs@@V?$allocator@VCEntry@CSkeletalMorphs@@@std@@@std@@QAEPAVCEntry@CSkeletalMorphs@@PAV34@0@Z` (was `?erase@CRetailVector_pod8@@QAEPAUSElement8@@PAU2@0@Z`), 0x00B6C0D0 `?erase@?$vector@UCSubPatchSorterEntry@@V?$allocator@UCSubPatchSorterEntry@@@std@@@std@@QAEPAUCSubPatchSorterEntry@@PAU3@0@Z` (was `?erase@CRetailVector_pod8@@QAEPAUSElement8@@PAU2@0@Z`), 0x00535E5A `?allocate@?$allocator@V?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@@std@@QAEPAV?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@2@IPBX@Z` (was `?allocate@CRetailAllocator_12@@QAEPAUelement@1@KPBX@Z`), 0x006C7FE0 `?erase@?$vector@U?$pair@JPAVCOpinionDeed@@@std@@V?$allocator@U?$pair@JPAVCOpinionDeed@@@std@@@2@@std@@QAEPAU?$pair@JPAVCOpinionDeed@@@2@PAU32@0@Z` (was `?erase@CRetailVector_pod8@@QAEPAUSElement8@@PAU2@0@Z`).

**Headers.** rebuild/include/stlport (fable_containers.h / fable_map.h) and the element types' engine headers, with the opt-ins a landed MATCH row already uses for each header; one explicit instantiation per row.

**Recipe (GEN4 tinst route, main 12-21).** Each row's landed caller binds an STLport template-member spelling the row's local model could not emit (LF22: tinst from the caller's declarations is NOT_EMITTED, the member is bodyless there). The row now includes the shared STLport header and its element type's shared header and explicitly instantiates that member; the probe grades it MATCH / RELOCATION_MATCH at the row address.
**Names.** Spellings found in a PDB name set are proven; the rest are the STLport spelling over the element type the caller fixes, listed as descriptive (DESCRIPTIVE.tsv, one-source:stlport-member).
**Element types.** Where no shared header defines the element type, the row declares a sized stub of it (size from the HEAD row's element model) or keeps the HEAD row's own element definition; models of classes that have a shared header are listed in LOCAL_MODEL_CLEANUP.tsv (owner decision b8b2bf130d; ship with SHIP_HDRMODEL_OK=1 when the file has lines).
**Tests unchanged.** The behaviour tests carry self-contained models.

**Link items cleared (10).** wrong bindings fixed: each row's callers bound a spelling no landed object defined at this address; the row now defines it.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (9).** 00440a70 split_unknown -> agree_descriptive; 0045036f split_unknown -> agree_descriptive; 00478743 split_unknown -> agree_descriptive; 0048ca00 split_unknown -> agree_descriptive; 00535e5a split_unknown -> agree_descriptive; 0056cad0 split_unknown -> agree_descriptive; 005b1dd9 split_unknown -> agree_descriptive; 0081c080 split_unknown -> agree_descriptive; 00b6c0d0 split_unknown -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: 10 template-instance rows take the STLport spellings their callers bind, their bodies compiled from the shared STLport header, 10 rows, 9 tracker moves (PB1 kit PB1_TINST_2)`
- Body: `10 template functions now compile from the shared STLport header under the names their callers use, so those calls reach the right address. Built at b1124e0a6a: 9 tracker moves expected (EXPECTED_MOVES.tsv).`

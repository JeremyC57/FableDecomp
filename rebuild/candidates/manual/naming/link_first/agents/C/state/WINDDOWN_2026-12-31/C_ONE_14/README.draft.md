# C_ONE_14: DRAFT of the README (kit not packed, not built)

Account C kit. 48 rows, 5 changed tests, 6 shared headers with new text behind 6 switches that are off by default.

**On top: open work and what needs reading**

- **OPEN WORK, 35 rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "classes replaced"). These tests are no evidence for the new texts: 0x006DBA50 0x006F25A0 0x00811380 0x00828CD0 0x00953BC0 0x009AE6B0 0x009C5310 0x009C7150 0x009C76D0 0x009C7850 0x00A45410 0x00A46460 0x00A85740 0x00A85870 0x00AA8F40 0x00AD84D0 0x00AF5330 0x00AF56E0 0x00AF6ED0 0x00B20B10 0x00B2F8E0 0x00BD8A10 0x00BD8D00 0x00C10BA0 0x00C113B0 0x00C11430 0x00C114B0 0x00C115D0 0x00C11650 0x00C11C00 0x00C27760 0x00C27890 0x00C35CA0 0x00CFD6C0 0x00D6AEA0.
- **8 rows change in names only** and keep the old test too: 0x00680460 0x00726610 0x00748AF0 0x008F2AE0 0x009BAA70 0x009C5110 0x009C6D60 0x00C21E20.
- **Five tests are changed.** 0x008077B0 stands in an unnamed namespace: its test now includes the row's own source and calls the class there. 0x00B21630, 0x00C1C030, 0x00C35D50 and 0x00C49650 take the new names.
- **Local classes without a shared header (4):** 0x00811380 CIsEventOfTypeAfterFrame; 0x00726610 CApplyAdditionalPlayerImpulseIfTooClose; 0x008077B0 CThingFilter_ViableProjectileAimingTarget; 0x00D6AEA0 CScriptThingView, which stood there before (it keeps the call of IsAlive in the inner loop virtual; a reference and a small inline function were each tried in its place, both times the own function differs).
- **Casts, not counted yet by the kit's own check:** 0x00C113B0 0x00C11430 0x00C114B0 0x00C115D0 0x00C11650 0x00C11C00 0x00C10BA0 0x00C21E20 hold reinterpret_cast in changed lines (storage of the sound classes).
- **Copies without a home:** 351 lines in COPY_NOHOME.tsv; same bytes found in Fable.exe 160 (no proof of the name), not found 52, too short to search 139. 30 have other bytes than at HEAD.

**New inline controls** (in the changed lines; NOT YET taken out one by one and measured, except where it says so)

- 0x006DBA50: forceinline on a specialised tree member, optimize "s" round it; FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY.
- 0x009AE6B0: FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY, FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY.
- 0x009C5310: FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL. 0x009C76D0: FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE. 0x009C7850: the same and FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY.
- 0x00AD84D0: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY.
- 0x00AF56E0: FABLE_RETAIL_STLP_COPY_NOINLINE and FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE. Measured: with __copy only declared, the used copy of vector<CEnginePrimitiveHandle>::erase differs from its home 0x00440D70 in one byte.
- 0x00B2F8E0: FABLE_RETAIL_STLP_VECTOR_ULONG_RESIZE_ERASE_SIZE_OWNERS.

## 1. What changes

Names as in the object. "descriptive" = with a line in DESCRIPTIVE.tsv, else the name of the PDBs or of the SDK (evidence: lists/LABELS.tsv, lists/ADDR_PLAN.tsv).

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00680460 | `?` | `??$__push_heap@PAU?$pair@W4EReactionSpeechType@@J@std@@HU12@V?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@std@@YIXPAU?$pair@W4EReactionSpeechType@@J@0@HHU10@V?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@Z` | descriptive |
| 0x006DBA50 | `??$GFSerialiseMapBinaryIn@VCDefString@@JU?$less@J@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@JVCDefString@@U?$less@J@std@@@std@@@Z` | `??$GFSerialiseMapBinaryIn@VCDefString@@JU?$less@J@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@JVCDefString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@3@@std@@@Z` | see LABELS.tsv |
| 0x006F25A0 | `?` | `?_M_insert_overflow@?$vector@PAVCProng@CDefendingCombatantInfo@@V?$allocator@PAVCProng@CDefendingCombatantInfo@@@std@@@std@@IAEXPAPAVCProng@CDefendingCombatantInfo@@ABQAV34@ABU__true_type@2@I_N@Z` | descriptive |
| 0x00726610 | `?for_each@@YI?AVCApplyAdditionalPlayerImpulseIfTooClose@@PAPAVCThingCreatureBase@@0V1@@Z` | `??$for_each@PAPAVCThingCreatureBase@@VCApplyAdditionalPlayerImpulseIfTooClose@@@std@@YI?AVCApplyAdditionalPlayerImpulseIfTooClose@@PAPAVCThingCreatureBase@@0V1@@Z` | descriptive |
| 0x00748AF0 | `?Copy_SThingPointerRecord10_00748af0@@YIPAUSThingPointerRecord10@@PBU1@0PAU1@ABUrandom_access_iterator_tag@@PAH@Z` | `??$__copy@PAU?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@std@@PAU12@H@std@@YIPAU?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z` | descriptive |
| 0x008077B0 | `??RCThingFilter_ViableProjectileAimingTarget@@QBE_NPAVCThing@@@Z` | `??RCThingFilter_ViableProjectileAimingTarget@?A0x5cbdcd6b@@QBE_NABVCThing@@@Z` | see LABELS.tsv |
| 0x00828CD0 | `?Copy_PairLongCountedPointer_00828cd0@@YIPAUSPairLongCountedPointer@@PBU1@0PAU1@ABUrandom_access_iterator_tag@@PAH@Z` | `??$__copy@PAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@std@@PAU12@H@std@@YIPAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z` | descriptive |
| 0x009BAA70 | `?fn_009baa70@@YIXPAUIC@@@Z` | `?InitClearMode@CPersistContext@@QAEXXZ` | see LABELS.tsv |
| 0x009C6D60 | `?__destroy_aux@std@@YIXPAVCBufferChunk@CFileInstaller@@0ABU__false_type@1@@Z` | `??$__destroy_aux@PAVCBufferChunk@CFileInstaller@@@std@@YIXPAVCBufferChunk@CFileInstaller@@0ABU__false_type@0@@Z` | descriptive |
| 0x009C7150 | `?erase@CRetailVector_CBufferChunk@@QAEPAUCBufferChunk_009c7150@@PAU2@0@Z` | `?erase@?$vector@VCBufferChunk@CFileInstaller@@V?$allocator@VCBufferChunk@CFileInstaller@@@std@@@std@@QAEPAVCBufferChunk@CFileInstaller@@PAV34@0@Z` | descriptive |
| 0x009C76D0 | `?DeallocateMemory@?$CArray@USStringPair8@@@@QAEXXZ` | `?DeallocateMemory@?$CArray@VCBufferChunk@CFileInstaller@@@@QAEXXZ` | see LABELS.tsv |
| 0x009C7850 | `?` | `?resize@?$vector@VCBufferChunk@CFileInstaller@@V?$allocator@VCBufferChunk@CFileInstaller@@@std@@@std@@QAEXI@Z` | see LABELS.tsv |
| 0x00A46460 | `?Move_CountedPointer_00a46460@@YIPAUCCountedPointer@@PAU1@00USIteratorTag@@1@Z` | `??$__copy@PAV?$CCountedPointer@VC3DSkeletalMorphParameter@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VC3DSkeletalMorphParameter@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z` | descriptive |
| 0x00AA8F40 | `?Move_CountedPointer_00aa8f40@@YIPAUCCountedPointer@@PAU1@00USIteratorTag@@1@Z` | `??$__copy@PAV?$CCountedPointer@VCChunkedFileChunk@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCChunkedFileChunk@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z` | descriptive |
| 0x00AF5330 | `?` | `?DeleteParticle@CParticleSystem@NParticleEngine@@QAE?AU?$_List_iterator@PAVCParticle@NParticleEngine@@U?$_Nonconst_traits@PAVCParticle@NParticleEngine@@@std@@@std@@AAU34@@Z` | descriptive |
| 0x00AF6ED0 | `?Copy_PairPSCTypeComponentInstance_00af6ed0@@YIPAUPairPSCTypeComponentInstance@@PBU1@0PAU1@ABUrandom_access_iterator_tag@@PAH@Z` | `??$__copy@PAU?$pair@W4EPSCType@NParticleEngine@@VCComponentInstance@2@@std@@PAU12@H@std@@YIPAU?$pair@W4EPSCType@NParticleEngine@@VCComponentInstance@2@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z` | descriptive |
| 0x00B20B10 | `?WriteToFile@CSplinePosParamData@@QBEXAAVCDataOutputStream@@@Z` | `?WriteBinary@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QBEXAAVCDataOutputStream@@@Z` | see LABELS.tsv |
| 0x00BD8A10 | `?` | `?_M_erase@?$_Rb_tree@KU?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@Z` | descriptive |
| 0x00BD8D00 | `??4CRetailTree_00bd8b30@@QAEAAU0@ABU0@@Z` | `??4?$_Rb_tree@KU?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@std@@QAEAAV01@ABV01@@Z` | descriptive |
| 0x00C1C030 | `?GetDefaultRate@CAudioDevice@@QAEKXZ` | `?GetSampleRate@CAudioResources@@QAEHXZ` | descriptive |
| 0x00C21E20 | `?FindInChildThenSelf@CLookupOwner_00c21e20@@QAEPAUCObject@@J@Z` | `?FindInChildThenSelf@CSoundEventSet@@QAEPAUCSoundEvent@@J@Z` | descriptive |
| 0x00C35CA0 | `?` | `_CODA_SourceIsPlaying@4` | see LABELS.tsv |
| 0x00C35D50 | `?Uninitialise@@YGXPAUCMarkedBufferOwner_00c43810@@@Z` | `_CODA_SourceReleaseQueue@4` | see LABELS.tsv |

The other rows keep their name and only call by better names or use the shared classes.

## Landing

Not written: Queue subject, checks, moves.

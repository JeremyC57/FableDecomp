# GEN_HAND_1C: CExpressionSet and its CVectorMap, and vector<C3DVertex2>

**Class rename.** Allowed by the owner's decision of 2026-12-22 (EXTRA_RULES, "rename all remaining invented classes to their real names").

**Proven names in this kit: 5 of the 13 CExpressionSet selves.** They wait with the family because they share its class model.
- Two PDB sets (Ego_r.pdb + FableWin.pdb): 0x0086F510 `CExpressionSet::GetRandomExpression`, 0x0086F590 `CExpressionSet::TransferBinaryOut`, 0x0086F600 `CExpressionSet::Add`.
- One PDB set (FableWin.pdb): 0x00870230 `CVectorMap<...>::Sort`, 0x00870250 `CVectorMap<...>::Update`.
- The other 8, and the 4 C3DVertex2 selves, are DESCRIPTIVE.

Hand kit: each new source is written on the shared headers, compiled at the row path, and its leaf equals the landed leaf (bytes and relocation shape).

**Family 1: CExpressionSet and its CVectorMap (Ego_r.pdb: `CVectorMap<EExpressionType, CExpressionSet::CEntry, ...> Expressions`).**
- PDB names: Add 0x0086F600, GetRandomExpression 0x0086F510, TransferBinaryOut 0x0086F590 (Ego_r.pdb + FableWin.pdb), the map's Sort 0x00870230 and
  Update 0x00870250 (FableWin.pdb, one set).
- DESCRIPTIVE: UpperBound 0x0086F1E0 (GetRandomExpression's search) and the std::sort tree 0x008701D0, 0x008700A0, 0x0086FE60, 0x0086F3E0, 0x0086FA00,
  0x0086FAC0, 0x0086EFF0. Add and TransferBinaryIn call that sort for their one map, so the element type is known.
- Callers 0x00729410, 0x007294A0 and 0x0086F680 bind the same spellings.
- `engine/CExpressionSet.h` gains one guarded opt-in (FABLE_RETAIL_CEXPRESSIONSET_ADD_GETRANDOMEXPRESSION, declarations only).

**Family 2: vector<C3DVertex2>.** DESCRIPTIVE: 0x00A94950, 0x00A95A10, 0x00A96B30, 0x00ABED70. The landed _M_fill_insert 0x00A97040 and
C3DMeshFileVerticesChunk::AddVertex 0x00ABCEB0 (PDB name) call them with that type.

**Corrected names.** 0x0086F600 was `CVectorMap<long, CLongMapValue8>::Add`, 0x0086F590 carried a record writer label.

**Catalog names.** ORACLE_EDITS.tsv gives the auto-re-candidates name of every renamed row.

**Three rows whose scaffold class was called CExpressionSet.** 0x00757500, 0x0081ACE0 and 0x0081AD50 defined `?TransferBinaryOut@CExpressionSet@@QBEXAAVCDataOutputStream@@@Z`, the name that 0x0086F590 takes
here, each with a body for another element size. They write the maps of CWoundMorphs (44-byte entries), CTextureMorphs (24) and CParticleMorphs (40); Ego_r.pdb and FableWin.pdb have all three names, and the landed callers
0x00675E20, 0x004E7822 and 0x004E78F2 bind them. The bytes are HEAD's.

**One differing copy that stays (DIFFCOPY_REF.tsv, reviewed by the coordinator).** The unit of 0x00A91640 (C3DPrimitive2::InitialiseFromMeshFileData, built with /d2inlT106) emits its own pick-any copy of `vector<C3DVertex2>::_M_insert_overflow`,
261 bytes against retail's 233 at 0x00A96B30. The row's own function does not use it; the unit's own pick-any copy of `_M_fill_insert` does. The row binds `_M_fill_insert` to 0x00A97040, whose retail body calls 0x00A96B30; retail calls
0x00A96B30 only from 0x00A97166 and 0x00ABEDC6. So the name is right, and with 0x00A96B30 as a home the cut link drops every other copy. HEAD has the identical copy under the same name and the kit does not touch the unit. Repair was
tried: with the helpers in retail's calling convention the unit's own function grows from 4,344 to 5,686 bytes and the copy is still not retail's (248 bytes).

**Two local classes.** 0x0081ACE0 and 0x0081AD50 hold a local CTextureMorphs and CParticleMorphs; at HEAD both rows held a local CExpressionSet. Neither class has a header of its own. engine/CTCHeroMorph.h defines both under its component
opt-ins, which need the whole component and do not declare TransferBinaryOut; the landed partner 0x0081B510 (CParticleMorphs::TransferBinaryIn) has a local model as well. Moving the three to that header is a header kit of its own.

**Tests.** All unchanged.

**A name that stood for another address.** 0x0086F680 (CExpressionSet::TransferBinaryIn) calls 0x00870040 and 0x008701D0 in retail, but at HEAD its object names the functions of 0x0081D920 and 0x0081E030
(link_first/CALL_TARGETS.tsv); the row grades as matching all the same, and a link would call the wrong functions. The row binds the resize and the sort of its own pair type now.

**Five further tracker moves, on rows outside the kit.** 0x0086F090, 0x0086F180, 0x0086F820, 0x0086FC00 and 0x0086FEB0 (the sort and vector helpers over `pair<EExpressionType, CExpressionSet::CEntry>`)
go from split_unknown to agree_std. Their own names are right at HEAD; the kit's rows 0x0086FA00 and 0x0086F600 were the last callers that bound them under the stand-in `CLongMapValue8`. Nothing of the five rows is edited.

**Undefined names.** Names that the kit's objects refer to and nothing defines: 20 at HEAD, 4 after the kit. New to the link: 0.

**Definer comparison (gate step 6b, both directions).** Run on the built objects with `strongdef_check.py` and `comdat_cmp.py`; log `logs/kit_6b.log`.
- New selves: 20. Landed units that define one of them: 3 copies:

| row | new self | selection here | landed definer | selection there | code identical | used there |
|---|---|---|---|---|---|---|
| 0x00A95A10 | `??$__uninitialized_copy@PAVC3DVertex2@@PAV1@@std@@YIPAVC3DVertex2@@PAV1@00ABU__false_type@0@@Z` | pick-any | 0x00A97040 | pick-any | yes | yes |
| 0x00A94950 | `??$__uninitialized_fill_n@PAVC3DVertex2@@IV1@@std@@YIPAVC3DVertex2@@PAV1@IABV1@ABU__false_type@0@@Z` | pick-any | 0x00A97040 | pick-any | yes | yes |
| 0x00A96B30 | `?_M_insert_overflow@?$vector@VC3DVertex2@@V?$allocator@VC3DVertex2@@@std@@@std@@IAEXPAVC3DVertex2@@ABV3@ABU__false_type@2@I_N@Z` | pick-any | 0x00A91640 | pick-any | NO | yes |

- Functions of other landed rows that the kit's objects emit: 19:

| row | function | selection here | home | selection of the home | code identical | origin |
|---|---|---|---|---|---|---|
| 0x00729410 | `??$GetSubDef@VCCreatureDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCreatureDef@@@@@Z` | strong | 0x00485815 | pick-any | NO | HEAD had it |
| 0x00729410 | `??1?$CDefPointer@$$CBVCCreatureDef@@@@QAE@XZ` | pick-any | 0x004854AF | pick-any | NO | HEAD had it |
| 0x007294A0 | `??$GetSubDef@VCCreatureDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCreatureDef@@@@@Z` | strong | 0x00485815 | pick-any | NO | HEAD had it |
| 0x007294A0 | `??1?$CDefPointer@$$CBVCCreatureDef@@@@QAE@XZ` | pick-any | 0x004854AF | pick-any | NO | HEAD had it |
| 0x0086F3E0 | `??$__unguarded_linear_insert@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@U12@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@std@@YIXPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@U10@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@Z` | pick-any | 0x0086F090 | pick-any | yes | new |
| 0x0086F600 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x0086F600 | `?Sort@?$CVectorMap@W4EExpressionType@@VCEntry@CExpressionSet@@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@@QAEXXZ` | pick-any | 0x00870230 | pick-any | yes | new |
| 0x0086F680 | `?Sort@?$CVectorMap@W4EExpressionType@@VCEntry@CExpressionSet@@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@@QAEXXZ` | pick-any | 0x00870230 | pick-any | yes | new |
| 0x0086F680 | `?Update@?$CVectorMap@W4EExpressionType@@VCEntry@CExpressionSet@@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@@QAEXXZ` | pick-any | 0x00870250 | pick-any | yes | new |
| 0x0086FA00 | `??$__copy_backward@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@PAU12@H@std@@YIPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z` | pick-any | 0x0086EFF0 | pick-any | yes | new |
| 0x0086FAC0 | `??$__copy_backward@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@PAU12@H@std@@YIPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z` | pick-any | 0x0086EFF0 | pick-any | yes | new |
| 0x0086FAC0 | `??$__linear_insert@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@U12@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@std@@YIXPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@0U10@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@Z` | pick-any | 0x0086FA00 | pick-any | yes | new |
| 0x00870250 | `?Sort@?$CVectorMap@W4EExpressionType@@VCEntry@CExpressionSet@@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@@QAEXXZ` | pick-any | 0x00870230 | pick-any | yes | new |
| 0x00A94950 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x00A95A10 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x00A96B30 | `??$__uninitialized_copy@PAVC3DVertex2@@PAV1@@std@@YIPAVC3DVertex2@@PAV1@00ABU__false_type@0@@Z` | pick-any | 0x00A95A10 | pick-any | yes | new |
| 0x00A96B30 | `??$__uninitialized_fill_n@PAVC3DVertex2@@IV1@@std@@YIPAVC3DVertex2@@PAV1@IABV1@ABU__false_type@0@@Z` | pick-any | 0x00A94950 | pick-any | yes | new |
| 0x00A96B30 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x00ABED70 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |

## Landing
- Queue subject: `land: CExpressionSet's expression map and vector<C3DVertex2> replace their invented record classes (GEN kit GEN_HAND_1C)`
- Body: `8 selves take PDB names (three are the TransferBinaryOut of CWoundMorphs, CTextureMorphs and CParticleMorphs), the others take descriptive names from their callers or callee tree. Sources move to the shared headers; every leaf keeps its bytes.`

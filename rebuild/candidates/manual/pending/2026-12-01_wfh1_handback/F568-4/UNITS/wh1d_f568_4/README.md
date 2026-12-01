# Unit wh1d_f568_4 = F568-4 (WH1D, workflow wfh1; HEAD 53ae959c97; tracker base = own sandbox base at that HEAD, 0 differences from g2/post_trk)

One row, one unit. 0x00B33010 CEnginePrimitiveRenderer::Render (self unchanged, agree_pdb) drops four row-local models for engine
headers, with three add-only opt-ins. Its calls into 0x00B842B0 / 0x00B38890 / 0x00B94060 (and 0x00B849F0 / 0x00B847B0) and its reads of
0x01436E60 / 0x01436E74 / 0x013CB508 now use the PDB spellings. 0x00B32AD0 (PreRenderLayer) is not closed: see "Not done".

## Item text corrected (F568-4 was partly stale at HEAD)
- `engine/CEngineScene.h` exists at HEAD (55 lines, no `RenderScene*` declaration) and `engine/CEngineRenderEnums.h` already defines
  `ESubPrimitiveType` (all 15 enumerators). This unit adds **no new header**, so the RHP37-3 same-named-class census does not apply.
- `engine/CEngineShadowRenderer.h`'s `_MEMBERS` branch includes `engine/CRenderStateCaptureBlock.h` -> `engine/CRenderStateManager.h`.
  That header defines `class CRenderStateManager`, which collides with HEAD's row-local `CRenderStateManager` capture view. So the row also
  moves its capture block onto the header's `CRenderStateScopedCaptureBlock` (FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_SCOPED_FORCEINLINE, as
  the landed 0x00BA6240 does). The ctor expands `StartCaptureBlock` on `CRenderStateCaptureBlock::StateManager` (0x013CB508). The dtor calls
  `RestoreCaptureBlock` 0x00A05840 after PostRenderLayer. Bytes are unchanged (leaf raw-equal). The catalog flags carry no /EH, so the scoped
  object adds no EH frame, and retail 0x00B33010 has none.
- Identity of 0x00B94060 confirmed by argument use: retail 0x00B330E9 `lea edx,[esp+14h] ; push edx ; call 0x00B38890 ; add eax,110h ;
  push eax ; push [ebp+4] ; call 0x00B94060`. That is `RenderSceneShadowBuffer(layer, PeekSceneData().CasterClipVolume)`
  (CShadowRendererSceneData +0x110 = CasterClipVolume, a CShadowClipVolume; the target `ret 8` takes two arguments).
- 0x00B847B0 is ClearType. Retail: `lea eax,[eax+eax*2+3] ; lea edx,[ecx+eax*8] ; jmp 0x00B84400` = DeleteList(GetList(type).Elements).
  That is the FableWin `?ClearType@CEngineSubPrimitiveRenderer@@QAEXW4ESubPrimitiveType@@@Z` (0x02DB27A0, between RenderType and GetCount)
  and the Ego_r one (0x00A2BC80). The Ego_r order ClearType 0x00A2BC80 / RadixSort 0x00A2BCA0 / SortList 0x00A2BE40 / RenderType 0x00A2BEA0
  matches retail 0x00B847B0 / 0x00B847D0 / 0x00B84990 / 0x00B849F0 (the last three are landed selves). Its landed self is the T3 stand-in
  `ConsAlloc::ConsVal`. Re-identifying it is not part of this unit (FOLLOWUPS F-WH1D-2).

## Row
- **0x00B33010** `?Render@CEnginePrimitiveRenderer@@UAEXABVCEngineComponentRenderParams@@@Z` (unchanged).
  - Moved onto headers: CRenderManagerCoreView / SCapturedRenderState / CRenderStateManager (row-local) -> engine/CRenderStateCaptureBlock.h
    CRenderStateScopedCaptureBlock. CEngineOcclusionRenderer / SSceneRenderInfo (stand-in) -> engine/CEngineShadowRenderer.h (_MEMBERS +
    new _PEEKSCENEDATA_DECL): `PeekRenderEnabled() && PeekRenderingTechnique() != SHADOW_RENDERING_TECHNIQUE_NONE`, then
    `scene->RenderSceneShadowBuffer((EEngineRenderLayer)params.Layer, GPShadowRenderer->PeekSceneData().CasterClipVolume)`.
    CEngineSubPrimitiveRenderer (row-local) -> engine/CEngineSubPrimitiveRenderer.h (_ADD + _RENDERTYPE_PASS23 + new _GETCOUNT_CLEARTYPE),
    with the CEngineRenderEnums.h enumerators instead of integers. CEngineScene (row-local) -> engine/CEngineScene.h (new _RENDERSCENE).
  - Datums: 0x01436E60 `g_pOcclusionRenderer` -> `NEngineInternal::GPShadowRenderer`; 0x01436E74 `g_pEngineSubPrimitiveRenderer` ->
    `NEngineInternal::GPSubPrimitiveRenderer` (both from Ego_d.pdb, ghidra_out/egod_carved_names.tsv: one PDB set, no descriptive line;
    the landed 0x00BB3E80 / 0x00BCA6B0 already bind them so). 0x013CB508 `g_pRenderStateManager` (CRenderManagerCoreView*) ->
    `CRenderStateCaptureBlock::StateManager` (Ego_d.pdb; landed binder 0x00BC9800).
  - SELF_SYMBOLS.tsv is header-only. The self is unchanged and rebuild/oracles/self_symbols.tsv has no 00b33010 line at HEAD.
    coordinator/apply_records.py would insert one from a SELF_SYMBOLS line, and the tracker dry run did not include such an insert.
  - Kept (HEAD's text): the row-local CEnginePrimitiveRenderer / CEngineRendererBase / CCamera / CEngineComponentRenderParams models and the
    `PreRenderLayer(long)` declaration (DEBT.tsv).
  - Test: HEAD's test is kept. It is a self-contained behavioural copy that includes neither the row nor any header. PASS in all four vland runs.
  - Catalog: unchanged. relabel.tsv and CATALOG.tsv are empty.

## Headers (HEADERS/, HEADERS_wh1d_f568_4.diff against the current repo copies; base cmp-equal to the repo at hand-back; add-only)
- engine/CEngineShadowRenderer.h `FABLE_RETAIL_CENGINESHADOWRENDERER_PEEKSCENEDATA_DECL` (and not `_PEEKSCENEDATA`): a declaration-only
  `const CShadowRendererSceneData PeekSceneData();` in the _MEMBERS class, right after the inline opt-in. The two opt-ins exclude each
  other (the SETMAXSORTDISTANCE_DECL pattern).
- engine/CEngineSubPrimitiveRenderer.h `FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_GETCOUNT_CLEARTYPE` (_ADD branch, next to PASS23 RenderType):
  `void ClearType(ESubPrimitiveType type);` and `unsigned long GetCount(ESubPrimitiveType type) const;`.
- engine/CEngineScene.h `FABLE_RETAIL_CENGINESCENE_RENDERSCENE`: `#include "engine/EEngineOcclusionLayer.h"` plus forward declarations, and
  the three public declarations RenderScene / RenderSceneShadowBuffer / RenderSceneAndCheckVisibility (Ego_r + FableWin spellings).
- The three macro names were unused before (grep of rebuild/ and tools/). pin_asserts: pinned 0 (every assert in the three files is
  already `FABLE_STATIC_ASSERT_AT`; evidence/pin_asserts.txt).

## Gates (evidence/)
- **vland** (vland/; repo vland.py --recheck-landed; overlay on the new side only; rv/p2 = final sources): non-strict RELOCATION_MATCH PASS
  on both sides. Strict: HEADER_POLICY on both sides, not worse. SHARED_HEADER_AVAILABLE warns drop 6 -> 3 (CRenderStateManager,
  CEngineSubPrimitiveRenderer and CEngineScene leave; CCamera, CEngineComponentRenderParams and CEnginePrimitiveRenderer are the kept HEAD
  views). First probe (rv/p1) already RELOCATION_MATCH.
- **objects** (objcmp/00b33010.txt, syms/): leaf raw-equal and masked-equal 892 / 892; the `// Leaf:` symbol is defined in the new object.
  DEF gained: pick-any `??0` / `??1CRenderStateScopedCaptureBlock`, `?StartCaptureBlock@CRenderStateManager@@QAEXPAX@Z`,
  `?PeekRenderingTechnique@CEngineShadowRenderer@@...`. DEF lost: pick-any `?OpenCaptureBlock@CRenderManagerCoreView@@QAEXXZ`.
  UND: exactly the 8 respelled callees / datums. No `??_7` / `??_G` / `??_E` / `??_R` in either object (syms/vftables.txt), so no
  vftable probe is needed.
- **.drectve** (drectve.txt): EQUAL.
- **pk** (pk/; repo pk_all --leaf --tsv --merge-anon --fold-eg): `# leaf` names the self. No NEQ on either side. Every copy is pickany NOADDR
  leafref n reach n (the gained four included), so they may land (R524-1). No reach-y copy, so no --addrs run.
- **layout, kept models** (layout/spec_wh1d_kept.tsv, LAYMOVE_wh1d_kept.tsv): 9 / 9 SAME_OFFSET. The kept self model's Scenes array now
  names the engine CEngineScene class (RHP37-4 case). Lines: CEnginePrimitiveRenderer sizeof 0x344 = 0x344, Scenes 0x338, LightIndexMode
  0x78, ShadowsActive 0xBD, SelfShadowing 0xBE; CEngineComponentRenderParams sizeof 12, Camera 0, Layer 4, Flags 8. The kept CCamera /
  CEngineComponentRenderParams / CEngineRendererBase / CEnginePrimitiveRenderer text blocks are character-identical, orig v rows
  (census/kept_models_cmp.txt).
- **layout, moved classes** (layout/spec_wh1d.tsv, LAYMOVE_wh1d.tsv; committed laymove.py r3, --new-inc = the overlay tree): all 8 field lines are
  SAME_OFFSET. They are: StateStack 8, StateStackSize 0x2808, CurrentBookmarkMask 0x2814, BookmarkDummyState 0x3A24, CStateStackElement.State 0,
  RenderEnabled 8, RenderingTechnique 0x334, CasterClipVolume 0x110. The two by-value sizeof pairs are SAME: CStateStackElement 8 = 8, and
  SSceneRenderInfo / CShadowRendererSceneData 0x240 = 0x240 (the PeekSceneData temporary).
  The four DIFF sizeof lines are pointer-only views: CRenderManagerCoreView 0x3A28 v CRenderStateManager 0x3A3C, CEngineOcclusionRenderer
  0x338 v CEngineShadowRenderer 0x340, and the method-only CEngineSubPrimitiveRenderer 1 v 0x190 and CEngineScene 1 v 0x5C. Each is reached
  only through a global pointer or a CEngineScene* element: no object, array, new or sizeof of them in the row. The new sizes are the retail
  ones (RTTI / `new` sizes cited in the headers).
- **callee pairs** (callee/pairs.txt; witness501s grade_src, data refs included; HEAD RELOCATION_MATCH 892 v new RELOCATION_MATCH 892, the
  same 63 offsets): the differential is exactly 8 lost / 8 gained, (ClearList -> ClearType, GetListSize -> GetCount, GetRenderInfo ->
  PeekSceneData, RenderOcclusion -> RenderSceneShadowBuffer, RenderList -> RenderType, and three datums). Absolute: each gained callee is its
  target's self (SELF_EQ: GetCount, PeekSceneData, RenderSceneShadowBuffer, RenderType). ClearType's target 0x00B847B0 has the T3 stand-in
  self. The datums have no self (PDB data names, already tabled under other witnesses).
- **table** (table/derive.txt; TABLE_CHANGES.tsv; HAND_TABLE_CHANGES.tsv; apply_table_dry.txt): 8 of 19 lines witnessed by 00b33010 do not
  reproduce. Changes: 4 `replace` (same target, same witness: 00b847b0 / 00b842b0 / 00b38890 / 00b94060) and 2 `delete` (RenderList
  00b849f0: the new RenderType pair is already tabled under 00b4a700, NF517; g_pOcclusionRenderer 01436e60: GPShadowRenderer is tabled under
  00bb3e80; neither old spelling has another emitter). HAND: 2 `rewitness` (R522-6: the old datum spellings are still emitted by other
  landed objects). `?g_pRenderStateManager@@3PAUCRenderManagerCoreView@@A` -> witness 00bad2e0 (also 00bcb800);
  `?g_pEngineSubPrimitiveRenderer@@3PAVCEngineSubPrimitiveRenderer@@A` -> witness 00bbddd0 (and 7 more). Both witnesses' grade_src are
  RELOCATION_MATCH with that pair. apply_table --dry: replace 4, delete 2, misses 0, multi-target 21 -> 21; HAND rewitness 2, misses 0,
  21 -> 21.
- **old-spelling census** (census/old_new_spellings.txt): ClearList(long) / GetListSize / RenderOcclusion / GetRenderInfo /
  CEngineOcclusionRenderer / g_pOcclusionRenderer / RenderList(long, bool) appear only in 0x00B33010. The HEAD test has same-named members of
  its own local structs, with no retail spelling. The two datum spellings are emitted by other objects (llvm-nm of HEAD-compiled 0x00BAD2E0,
  0x00BCB800, 0x00BBDDD0, 0x00BBA340, 0x00BB6AB0, 0x00BBBF70, 0x00BE0CD0, 0x00BABF70, 0x00B9A4A0, 0x00BCC700), so they are rewitnessed,
  not deleted. No self_symbols line or landed `// Leaf:` names a gained pick-any copy.
- **includers** (includers/<Header>.txt; hclosure): CEngineShadowRenderer.h 45 rows, CEngineSubPrimitiveRenderer.h 25 and CEngineScene.h 60
  (97 distinct). equiv_check (equiv/): real tree 0 / 97 differ. Token tree (a token planted in each of the three headers): 64 rows flag. The
  other 33 are CEngineScene.h closure rows where the header is NOT_INCLUDED under their own defines (noflag_why.txt, 66 / 66 files).
  0x00B33010 reaches the headers only in its new source.
- **includer sample** (includers/sample_objeq.txt; HEAD tree v overlay, objeq.sh): 13 / 13 SYMS_EQUAL SECTIONS_EQUAL. The sample:
  0x00B38890 (includes the shadow header under a #define rename), 0x00B9A4A0 (inline _PEEKSCENEDATA + ADDTYPED), 0x00B4A700 (RENDERTYPE_PASS23),
  0x00B33B50 (SETMAXSORTDISTANCE_DECL), 0x00B84470 (CTOR), 0x00B847D0 (RADIXSORT branch), 0x00B328C0 (CEngineScene PRELOADPRIMITIVES + shadow
  _MEMBERS / _PEEKSCENEDATA), 0x00B94BF0 (GETMAPAT), 0x00B947E0 (GETMAXAVERAGEPRIMITIVESPERCELL), 0x00BA6240 (PEEKMINWCLAMP + PEEKSCENEDATA),
  0x00B4FC10 (four shadow opt-ins), 0x00BB3E80 (SHADOWFUNC) and 0x00B26360 (plain retail branches).
- **definer link** (link/; EXPECT.txt written before the run): the five callee rows (HEAD sources) + HEAD v new 0x00B33010: duplicates 0 -> 0,
  added 0. Control (the new set + a planted second copy of the new object): added exactly 1,
  `?Render@CEnginePrimitiveRenderer@@UAEXABVCEngineComponentRenderParams@@@Z`, as stated. Unresolved (link/unresolved_callees.txt): the HEAD
  set leaves the five stand-ins unresolved; the new set resolves GetCount / PeekSceneData / RenderSceneShadowBuffer / RenderType. ClearType
  stays unresolved, as ClearList did, because 0x00B847B0's object defines the ConsVal stand-in.
- **name_gate** (ng/): FAIL(26) -> FAIL(8). The 8 left: the kept PreRenderLayer(long) call (0x00B32AD0, see "Not done"), the RELOC_NAME
  catalog labels of 0x01436E60 / 0x00B847B0 / 0x01436EA0, and the kept views (3 SHARED_HEADER + LOCAL_CLASS CEngineRendererBase).
- **hash-keyed lists** (hashlists.txt): 0 lines for 00b33010 in datum_witnesses / einit_anchors / einit_thunks.
- **T3** (T3_PULL.tsv, T3_CLOSED.tsv, evidence/t3_grep.txt: grep of every relocation target and 0x00B33010, any column, case-blind).
  Six lines. nf303 680 / 682 / 686 (the 0x00B94060 / 0x00B38890 / 0x00B842B0 stand-in lines) are closed, answered by this unit.
  nf297 419 (column 2 0x00B32AD0; **column 3 names `binder 0x00B33010`**, so the lander holds the row unless the line is pulled;
  PreRenderLayer is kept), nf301 483 (0x00A05840, pair unchanged) and nf300 505 (0x00B84990; names 0x00B849F0 in column 4) are
  pull_and_restore (R505-1).
- **tracker** (trkdiff.txt; EXPECT.txt written first): agree_pdb 32,685 -> 32,689; 0 NEW_SPLIT. Status moves = EXPECTED_MOVES.tsv:
  0x00B38890 / 0x00B842B0 / 0x00B94060 / 0x01436E60 split_fixable -> agree_pdb, and 0x00B847B0 split_unknown -> split_fixable (2 = 2
  spellings, stand-in ClearList -> PDB ClearType: a narrowing, R513-2 / R516-2). **One expectation differed:** EXPECT said 0x00B847B0
  stays split_unknown; it moved to split_fixable because the binder spelling is now a PDB one. Spelling-only changes: 0x00B849F0 3 -> 2;
  0x013CB508 6 = 6 (the CoreView spelling is rewitnessed to 00bad2e0); 0x01436E74 2 = 2 (rewitnessed to 00bbddd0).
- **row-file includers / macro names** (census/old_new_spellings.txt): no landed file includes `_00b33010.cpp`; the three new opt-in macro
  names occur nowhere in rebuild/ or tools/ outside candidates/manual.
- **land_check pre** (land_check_pre_rundir.txt): screen OK. It stops at holds only because the wfh1 claim line is still `claimed`.

## Not done (follow-up)
- 0x00B32AD0 PreRenderLayer: the binder keeps `?PreRenderLayer@CEnginePrimitiveRenderer@@QAEXJ@Z`. Changing the parameter type inside the
  kept row-local CEnginePrimitiveRenderer model is more than R522-7's rename. The PDB `W4EEngineRenderLayer` call needs the self moved onto
  engine/CEnginePrimitiveRenderer.h: `_MEMBERS` SceneList at +0x338, SharedData CurrentOcclusionLayer +0x78 / OcclusionEnable +0xBD /
  OcclusionHierarchyEnable +0xBE, `_PRERENDERLAYER`, plus new declarations for the Render override, RenderNonsortedPrimitives and
  PostRenderLayer. FOLLOWUPS line F-WH1D-1.

## Locks / landing
Lock 00b33010 (WH1D) taken at HEAD with the marker absent; released at hand-back. orig/ (source + test) and the three header bases were
cmp-equal to the repo before the tracker run. Lands: rows/00b33010.cpp, HEADERS_wh1d_f568_4.diff, TABLE_CHANGES.tsv (4 replace + 2 delete),
HAND_TABLE_CHANGES.tsv (2 rewitness), SELF_SYMBOLS.tsv (unchanged self), T3 closes (3).
